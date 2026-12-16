#!/usr/bin/env python3
"""Syntax highlighter for the notebook.

Reads every file in codes/ and preview/ and writes a coloured copy to
build/highlight/. latexmk runs it before each build (see latexmkrc).
Only the Python standard library is needed.

Token classes written to the output (colours are in config/theme.tex):
  k keyword   t type     f function   p parameter   s string
  e escape    n number   c comment    o operator    x plain text
  d declared class or namespace name  h directive (#define)
  i included file        b true/false l nullptr
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "highlight"
CPP_EXT = {".cpp", ".cc", ".h", ".hpp", ".sublime-build", ".java"}

KEYWORDS = set("""
alignas alignof and asm break case catch co_await co_return co_yield concept
const const_cast consteval constexpr constinit continue decltype default delete
do dynamic_cast else explicit export extern final for friend goto if inline
mutable namespace new noexcept not operator or override private protected public
register reinterpret_cast requires return sizeof static static_assert
static_cast switch template this thread_local throw try typedef typeid typename
using virtual volatile while xor class struct enum union
""".split())
BUILTIN = set("""
auto bool char char8_t char16_t char32_t double float int long short signed
unsigned void wchar_t __int128 __float128
""".split())
CONSTANTS = set("""
true false nullptr NULL INT_MAX INT_MIN UINT_MAX LONG_MAX LONG_MIN LLONG_MAX
LLONG_MIN ULLONG_MAX DBL_MAX DBL_MIN DBL_EPSILON M_PI M_E __LINE__ __FILE__
__func__ __VA_ARGS__ RAND_MAX CLOCKS_PER_SEC
""".split())
TYPES = set("""
string vector array deque list forward_list set multiset map multimap
unordered_set unordered_map unordered_multiset unordered_multimap stack queue
priority_queue pair tuple bitset complex function optional variant any span
string_view stringstream istringstream ostringstream istream ostream ifstream
ofstream less greater equal_to hash plus minus initializer_list numeric_limits
random_device mt19937 mt19937_64 uniform_int_distribution
uniform_real_distribution exception runtime_error logic_error invalid_argument
out_of_range unique_ptr shared_ptr weak_ptr true_type false_type
tree null_type rb_tree_tag tree_order_statistics_node_update gp_hash_table
cc_hash_table ios ios_base
ll LL lli ull ULL ld LD db lll uint i8 i16 i32 i64 i128 u8 u16 u32 u64 u128
pii pll pil pli pdd vi vl vll vb vc vs vd vii vpii vpll vvi vvl vvll
""".split())
NAMESPACES = {"std", "chrono", "__gnu_pbds", "__gnu_cxx", "numbers", "ranges"}
# Functions that people shorten, as in "#define pb push_back".
SHORTENED = set("""
push_back pop_back emplace_back push_front pop_front make_pair make_tuple
insert erase emplace lower_bound upper_bound order_of_key find_by_order
__builtin_popcount __builtin_popcountll __gcd memset
""".split())
CASTS = {"static_cast", "dynamic_cast", "const_cast", "reinterpret_cast"}

LEX = re.compile(r"""
  (?P<ws>\s+)
| (?P<c>//[^\n]*|/\*.*?\*/)
| (?P<s>(?:u8|[uUL])?R"(?P<d>[^()\\\s]*)\(.*?\)(?P=d)"
      | (?:u8|[uUL])?"(?:\\.|[^"\\\n])*"
      | (?:u8|[uUL])?'(?:\\.|[^'\\\n])+')
| (?P<n>(?:0[xX][0-9a-fA-F']+(?:\.[0-9a-fA-F']*)?(?:[pP][+-]?\d+)?
      | 0[bB][01']+
      | (?:\d[\d']*\.?[\d']*|\.\d[\d']*)(?:[eE][+-]?\d+)?)[a-zA-Z_]*)
| (?P<id>[A-Za-z_]\w*)
| (?P<o><=>|<<=|>>=|\.\.\.|->\*|::|->|\+\+|--|<<|<=|>=|==|!=|&&|\|\||\#\#
      |[-+*/%&|^]=|.)
""", re.X | re.S)
PUNCT = set("()[]{};,.:#\\@$`") | {"::", "->", "..."}


class Tok:
    __slots__ = ("kind", "text", "cls")

    def __init__(self, kind, text):
        self.kind, self.text = kind, text
        self.cls = {"c": "c", "s": "s", "n": "n"}.get(kind, "x")


def lex(src):
    return [Tok(m.lastgroup if m.lastgroup != "d" else "s", m.group())
            for m in LEX.finditer(src)]


# --------------------------------------------------------------------- C++

def split_preprocessor(src):
    """Yield (is_directive, text). Continued lines stay together."""
    lines, i, buf = src.splitlines(keepends=True), 0, []
    while i < len(lines):
        if lines[i].lstrip().startswith("#"):
            if buf:
                yield False, "".join(buf)
                buf = []
            j = i
            while lines[j].rstrip("\n").endswith("\\") and j + 1 < len(lines):
                j += 1
            yield True, "".join(lines[i:j + 1])
            i = j + 1
        else:
            buf.append(lines[i])
            i += 1
    if buf:
        yield False, "".join(buf)


def match_paren(t, i):
    """Index of the bracket that closes t[i]."""
    depth = 0
    for j in range(i, len(t)):
        if t[j].text in ("(", "[", "{"):
            depth += 1
        elif t[j].text in (")", "]", "}"):
            depth -= 1
            if depth == 0:
                return j
    return len(t) - 1


def real_tokens(toks):
    return [k for k in toks if k.kind not in ("ws", "c")]


def read_define(toks):
    """(name, parameters, body) of a #define line, with token lists."""
    real = real_tokens(toks)
    if len(real) < 3 or real[1].text != "define":
        return None
    at = toks.index(real[2])
    if at + 1 < len(toks) and toks[at + 1].text == "(":   # no space before "("
        end = match_paren(real, 3)
        return real[2], real[4:end], real[end + 1:]
    return real[2], [], real[3:]


def collect_macros(parts, types, loops):
    """Macros that stand for a type (ll) or start a statement (rep)."""
    for directive, toks in parts:
        found = directive and read_define(toks)
        if not found or not found[2]:
            continue
        name, params, body = found
        words = [k.text for k in body]
        if words[0] in KEYWORDS - {"const"} and words[0] not in CASTS | {
                "sizeof", "new", "not", "this", "decltype"}:
            loops.add(name.text)
        elif not params and all(
                w in BUILTIN | types | {"const", "<", ">", ">>", ",", "*", "&",
                                        "::", "std"} for w in words):
            types.add(name.text)


class Cpp:
    def __init__(self, tokens, types, loops=()):
        self.t = real_tokens(tokens)
        self.types = types
        self.loops = loops    # macros such as rep(i, a, b)
        self.namespaces = set(NAMESPACES)
        self.angle = {}       # index of template '<' -> index of its '>'
        self.angle_end = {}   # and the reverse

    def text(self, i):
        return self.t[i].text if 0 <= i < len(self.t) else ""

    def is_id(self, i):
        return (0 <= i < len(self.t) and self.t[i].kind == "id"
                and self.text(i) not in KEYWORDS | BUILTIN | CONSTANTS)

    def is_type(self, i):
        w = self.text(i)
        return (0 <= i < len(self.t) and self.t[i].kind == "id"
                and (w in BUILTIN or w in self.types)
                and self.text(i - 1) not in (".", "->"))

    # -- names declared in this file
    def collect_types(self):
        t = self.t
        for i, k in enumerate(t):
            w = k.text
            if w in ("struct", "class", "union", "enum", "typename"):
                j = i + 1
                while self.text(j) == "...":
                    j += 1
                if self.is_id(j) and self.text(j + 1) not in ("::", "."):
                    self.types.add(self.text(j))
            elif w == "namespace" and self.is_id(i + 1):
                self.namespaces.add(self.text(i + 1))
            elif w == "using" and self.is_id(i + 1) and self.text(i + 2) == "=":
                self.types.add(self.text(i + 1))
            elif w == "typedef":
                j = i
                while j < len(t) and self.text(j) != ";":
                    j += 1
                if self.is_id(j - 1):
                    self.types.add(self.text(j - 1))
            elif self.is_id(i) and re.fullmatch(r"\w+_t", w):
                self.types.add(w)
            elif (w == "(" and self.is_id(i + 1) and self.text(i + 2) == ")"
                  and i + 3 < len(t) and t[i + 3].kind in ("id", "n")
                  and self.text(i + 3) not in KEYWORDS
                  and (i == 0 or t[i - 1].kind == "o" and
                       self.text(i - 1) not in (")", "]", ">")
                       or self.text(i - 1) == "return")):
                self.types.add(self.text(i + 1))      # cast: "(ld)x"
            elif (self.is_id(i) and w not in self.loops and self.is_id(i + 1)
                  and self.text(i - 1) not in (".", "->", "goto")):
                self.types.add(w)     # "P a": only a type can precede a name

    # -- template brackets versus less-than
    def match_angles(self):
        t = self.t
        for i, k in enumerate(t):
            if k.text != "<" or i == 0 or i in self.angle:
                continue
            prev = self.text(i - 1)
            sure = prev == "template" or prev in CASTS or self.is_type(i - 1)
            if not sure and not self.is_id(i - 1):
                continue
            stack, j = [i], i + 1
            pairs = []
            while j < len(t) and stack:
                w = self.text(j)
                if w == "<":
                    stack.append(j)
                elif w in (">", ">>"):
                    for _ in w:
                        if stack:
                            pairs.append((stack.pop(), j))
                elif w == "(" and sure:
                    j = match_paren(t, j)
                elif w in (";", "{", "}", "&&", "||", ")", "("):
                    break
                elif not sure and not (self.is_type(j) or w in
                                       (",", "*", "&", "::", "const")):
                    break
                j += 1
            if stack:
                continue
            for a, b in pairs:
                self.angle[a] = b
                self.angle_end[b] = a

    def in_init_list(self, i):
        """True for "x" in "Point(int a) : x(a), y(a) {}"."""
        return self.text(i - 1) == "," or (
            self.text(i - 1) == ":" and
            self.text(i - 2) not in ("public", "private", "protected"))

    # -- the head of a declaration such as "const vector<int>& name("
    def declares(self, i):
        """True if the tokens just before t[i] name a type."""
        j = i - 1
        while self.text(j) in ("*", "&", "&&", "const"):
            j -= 1
        if j in self.angle_end:
            a = self.angle_end[j]
            return self.text(a - 1) not in CASTS | {"template"}
        return self.is_type(j)

    def params_look_declared(self, i):
        """t[i] is '('. Is this a parameter list, not a list of values?"""
        j = i + 1
        if self.text(j) in (")", "const", "typename", "..."):
            return True
        if not self.is_type(j):
            return self.text(j + 1) == "::" and self.is_type(j + 2)
        j += 1
        if self.angle.get(j) is not None:
            j = self.angle[j] + 1
        # "int a", "int&", "int)", "int," declare; "int(x)", "T{...}" do not
        return self.text(j) not in ("(", "{", ".", "::")

    def mark_params(self, i):
        """Mark the parameter names in the list that opens at t[i]."""
        end, j = match_paren(self.t, i), i + 1
        while j < end:
            if j in self.angle:
                j = self.angle[j]
            elif self.text(j) in ("(", "[", "{"):
                j = match_paren(self.t, j)
            elif (self.is_id(j) and self.text(j + 1) in (",", ")", "=", "[")
                  and (self.declares(j) or self.text(j - 1) == "...")):
                self.t[j].cls = "p"
                if self.text(j + 1) == "=":      # skip the default value
                    while j < end and self.text(j) != ",":
                        if self.text(j) in ("(", "[", "{"):
                            j = match_paren(self.t, j)
                        j += 1
            j += 1

    def run(self, in_block=False):
        self.collect_types()
        self.match_angles()
        scopes = ["block" if in_block else "decl"]
        head = []             # words since the last ; { }
        paren = 0
        for i, k in enumerate(self.t):
            w, prev, nxt = k.text, self.text(i - 1), self.text(i + 1)
            if k.kind == "o":
                if w not in PUNCT and not (i in self.angle or i in self.angle_end):
                    k.cls = "o"
                if w in "([":
                    paren += 1
                elif w in ")]":
                    paren -= 1
                if w == "[" and (prev in ("=", "(", ",", "return", "{", ";", "")
                                 ) and self.text(match_paren(self.t, i) + 1) == "(":
                    self.mark_params(match_paren(self.t, i) + 1)     # lambda
                if w == "{":
                    is_decl = paren == 0 and "(" not in head and any(
                        h in ("struct", "class", "union", "namespace", "extern")
                        for h in head)
                    scopes.append("decl" if is_decl else "block")
                if w == "}" and len(scopes) > 1:
                    scopes.pop()
                if w in ("{", "}") or (w == ";" and paren == 0):
                    head = []
                else:
                    head.append(w)
                continue
            head.append(w)
            if k.kind != "id" or k.cls == "p":
                continue
            if w in CONSTANTS:
                k.cls = ("b" if w in ("true", "false") else
                         "l" if w in ("nullptr", "NULL") else "n")
            elif w in KEYWORDS or (w in self.loops and prev not in (".", "->")):
                k.cls = "k"
            elif w in BUILTIN:
                k.cls = "t"
            else:
                k.cls = self.name_class(i, scopes[-1] == "decl" and paren == 0)
                if head[0] == "typedef" and nxt == ";":
                    k.cls = "t"
                if k.cls == "f" and nxt == "(" and self.declares(i):
                    self.mark_params(i + 1)
                if (k.cls == "t" and nxt == "(" and scopes[-1] == "decl"
                        and paren == 0 and not self.in_init_list(i)
                        and self.params_look_declared(i + 1)):
                    self.mark_params(i + 1)      # constructor
        for i, k in enumerate(self.t):           # operator+(const P& o)
            if k.text == "operator":
                j = i + 1
                if self.text(j) == "(":          # operator()(...)
                    j = match_paren(self.t, j) + 1
                while j < len(self.t) and self.text(j) != "(":
                    j += 1
                if j < len(self.t) and self.params_look_declared(j):
                    self.mark_params(j)

    def name_class(self, i, decl_scope):
        w, prev, nxt = self.text(i), self.text(i - 1), self.text(i + 1)
        member = prev in (".", "->")
        if w in self.namespaces and (nxt == "::" or prev == "namespace"):
            return "d"
        if nxt == "::":
            return "t"
        if prev in ("struct", "class", "union", "enum", "typename"):
            return "d" if nxt != "." else "x"
        if not member and w in self.types:
            # "T name" declares a variable or function even if a type shares it
            if not (self.declares(i) and nxt in ("(", ";", ",", "=", ")")):
                return "t"
        call = nxt == "("
        if i + 1 in self.angle and self.text(self.angle[i + 1] + 1) == "(":
            call = True
        if not call:
            return "x"
        if member:
            return "f"
        if decl_scope:
            if self.in_init_list(i):
                return "x"
            if self.declares(i):
                return "f" if self.params_look_declared(i + 1) else "x"
            return "f"
        # inside a function body "vector<int> v(n)" is a variable
        j = i - 1
        while self.text(j) in ("*", "&"):
            j -= 1
        if self.declares(i) and (j == i - 1 or self.is_type(j)
                                 or j in self.angle_end):
            return "x"
        return "f"


def template_aliases():
    """Type aliases and loop macros of the team template hold in every file."""
    types, loops = set(TYPES), set()
    path = ROOT / "codes" / "01-setup" / "template.cpp"
    if path.exists():
        parts = [(d, lex(text)) for d, text in
                 split_preprocessor(path.read_text(encoding="utf-8"))]
        t = [k.text for d, toks in parts if not d for k in real_tokens(toks)]
        for i, w in enumerate(t):
            if w == "using" and t[i + 2:i + 3] == ["="]:
                types.add(t[i + 1])
            elif w == "typedef" and ";" in t[i:]:
                types.add(t[t.index(";", i) - 1])
        collect_macros(parts, types, loops)
    return types, loops


def highlight_cpp(src):
    types, loops = template_aliases()
    parts = [(d, lex(text)) for d, text in split_preprocessor(src)]
    collect_macros(parts, types, loops)
    code = [k for d, toks in parts if not d for k in toks]
    Cpp(code, types, loops).run()
    for directive, toks in parts:
        if not directive:
            continue
        real = real_tokens(toks)
        name = real[1].text if len(real) > 1 else ""
        real[0].cls = "h"
        if len(real) > 1:
            real[1].cls = "h"
        if name == "include":
            for k in real[2:]:
                k.cls = "i"
        elif name == "define" and len(real) > 2:
            macro, params, body = read_define(toks)
            Cpp(body, types, loops).run(in_block=True)
            if not params and len(body) == 1 and body[0].text in SHORTENED:
                body[0].cls = "f"
            for k in params:
                if k.kind == "id":
                    k.cls = "p"
            macro.cls = ("k" if macro.text in loops else
                         "t" if macro.text in types | BUILTIN else
                         "f" if params or len(real) > 3 + len(body)
                         or (body and body[0].cls == "f" and len(body) == 1)
                         else "x")
        elif name in ("if", "elif"):
            Cpp(real[2:], types, loops).run(in_block=True)
    return [k for _, toks in parts for k in toks]


# ------------------------------------------------------------ bash, Python

SIMPLE = {
    "bash": (r"(?P<c>(?<![\w$])\#[^\n]*)"
             r"|(?P<s>\"(?:\\.|[^\"\\])*\"|'[^']*')"
             r"|(?P<p>\$\{[^}]*\}|\$[\w@#?*!]+)"
             r"|(?P<n>(?<![\w.])\d+(?![\w.]))"
             r"|(?P<w>[A-Za-z_][\w.+-]*)"
             r"|(?P<o>&&|\|\||<<|>>|\+\+|[|<>=!&+*-])|(?P<x>.)",
             set("if then elif else fi for while until do done case esac in "
                 "function break continue return exit".split()),
             set("echo cat diff rm cp mv mkdir chmod read printf test time "
                 "timeout ulimit cmp g++ gcc python3 sort head tail".split())),
    "python": (r"(?P<c>\#[^\n]*)"
               r"|(?P<s>[rbfRBF]*(?:\"\"\".*?\"\"\"|'''.*?'''"
               r"|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'))"
               r"|(?P<n>(?<!\w)(?:0[xXbB][\da-fA-F_]+|\d[\d_]*\.?\d*(?:[eE][+-]?\d+)?))"
               r"|(?P<w>[A-Za-z_]\w*)"
               r"|(?P<o>\*\*|//|->|[-+*/%=<>!&|^~]=?)|(?P<x>.)",
               set("and as assert async await break class continue def del elif "
                   "else except finally for from global if import in is lambda "
                   "nonlocal not or pass raise return try while with yield".split()),
               set()),
}


def highlight_simple(src, lang):
    pattern, keywords, commands = SIMPLE[lang]
    out = []
    for m in re.finditer(pattern, src, re.S):
        kind, text = m.lastgroup, m.group()
        k = Tok("s" if kind == "s" else "x", text)
        k.cls = kind
        if kind == "w":
            after = src[m.end():m.end() + 1]
            k.cls = ("b" if lang == "python" and text in ("True", "False", "None")
                     else "k" if text in keywords
                     else "f" if text in commands
                     or (lang == "python" and after == "(") else "x")
        out.append(k)
    return out


# ------------------------------------------------------------------- output

ESCAPE = re.compile(r"""\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|.)"""
                    r"""|%[-+#0]*\d*(?:\.\d+)?(?:ll|l|h|L)?[diufFeEgGxXoscp]""")
SHELL_VAR = re.compile(r"\$\{[^}]*\}|\$[\w@#?*!]+")
TEX = {"\\": r"\HLbs{}", "{": r"\HLob{}", "}": r"\HLcb{}"}


def tex(cls, text):
    """One token as TeX. A token never crosses a line end."""
    out = []
    for n, line in enumerate(text.split("\n")):
        if n:
            out.append("\n")
        if line.strip() == "" or cls == "x":
            out.append("".join(TEX.get(ch, ch) for ch in line))
        elif line:
            body = line.lstrip(" ")
            out.append(" " * (len(line) - len(body)))
            out.append(r"\HL%s{%s}" % (
                cls, "".join(TEX.get(ch, ch) for ch in body)))
    return "".join(out)


def string_parts(text, lang):
    """Split a string into plain parts and escapes, formats or variables."""
    if lang == "cpp" and re.match(r'\w*R"', text):
        return [("s", text)]
    if lang == "bash" and text[0] == "'":
        return [("s", text)]
    pattern, cls = (SHELL_VAR, "p") if lang == "bash" else (ESCAPE, "e")
    out, last = [], 0
    for m in pattern.finditer(text):
        out += [("s", text[last:m.start()]), (cls, m.group())]
        last = m.end()
    return [p for p in out + [("s", text[last:])] if p[1]]


def highlight(path):
    src = path.read_text(encoding="utf-8").expandtabs(4).rstrip() + "\n"
    if path.suffix in CPP_EXT:
        lang, toks = "cpp", highlight_cpp(src)
    elif path.suffix == ".sh":
        lang, toks = "bash", highlight_simple(src, "bash")
    elif path.suffix == ".py":
        lang, toks = "python", highlight_simple(src, "python")
    else:
        lang, toks = "text", [Tok("ws", src)]
    if "".join(k.text for k in toks) != src:
        sys.exit("highlight.py: lost text in %s" % path)
    out = []
    for k in toks:
        parts = string_parts(k.text, lang) if k.cls == "s" and k.kind == "s" \
            else [(k.cls, k.text)]
        out += [tex(c, s) for c, s in parts]
    return "".join(out)


def main():
    for folder in ("codes", "preview"):
        for path in sorted((ROOT / folder).rglob("*")):
            if not path.is_file() or path.name.startswith("."):
                continue
            if path.suffix in (".tex", ".pdf", ".exe"):
                continue
            target = OUT / path.relative_to(ROOT)
            target = target.with_name(target.name + ".tex")
            new = highlight(path)
            if not target.exists() or target.read_text(encoding="utf-8") != new:
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_text(new, encoding="utf-8")


if __name__ == "__main__":
    main()
