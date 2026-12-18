# cp-notebook

ICPC-style team notebook of **EWU_AIRStrike** (East West University).
A4 landscape, three columns (four on the geometry page), at most 25 pages, not counting the cover. The built file is [EWU_AIRStrike.pdf](EWU_AIRStrike.pdf).

## Build

```sh
make         # builds EWU_AIRStrike.pdf
make theme   # builds preview/theme.pdf, a test page for the code colours
make clean   # removes build/
```

Needs a TeX distribution with XeLaTeX and latexmk (TeX Live, MacTeX or TinyTeX) and Python 3.
On Overleaf, set the compiler to XeLaTeX and the main file to `main.tex`.

## Layout

| Path | Contents |
| --- | --- |
| `main.tex` | Order of the sections |
| `config/team.tex` | Team name, members, page limit |
| `config/colors.tex` | Codeforces rank colours |
| `config/layout.tex` | Page size, margins, columns, header, all vertical spacing |
| `config/headings.tex` | Section bars and table of contents |
| `config/theme.tex` | Choice of code theme: `perldoc` (current) or `monokai` |
| `config/themes/` | The colours of each theme |
| `config/code.tex` | Code font, line grid, line wrapping |
| `config/figures.tex` | Colours, line styles and layout of the geometry page |
| `config/cheats.tex` | Tables of code and meaning (`cheats`, `cheatpairs`) |
| `tools/highlight.py` | Finds keywords, types, functions and so on; runs on every build |
| `sections/` | One file per section |
| `codes/` | The code, one folder per section |
| `figures/` | The diagrams, one TikZ file each |
| `preview/` | Test page for the code theme, not part of the notebook |
| `assets/` | Logo and JetBrains Mono |

## Add a code

1. Save the file, for example `codes/04-graph/bfs.cpp`.
2. Add a line to `sections/04-graph.tex`:

   ```latex
   \code{BFS (Breadth First Search)}{04-graph/bfs.cpp}
   ```

Optionally, put a note and the complexities between the title and the code. Use any of the three;
what you leave out is not printed. All of it is normal LaTeX, so keep the braces around each value:

```latex
\code[
  note={Shortest path from $s$, all weights $w \ge 0$.},
  time={$O((V+E)\log V)$},
  memory={$O(V+E)$}
]{Dijkstra (Shortest Path)}{04-graph/dijkstra.cpp}
```

The file extension sets the language: `.cpp`, `.h`, `.java`, `.sh` and `.py` are coloured, anything else
is printed plain. Numbering and contents update by themselves.
Start every `\section` with a `\code` or `\subsection`.

Up to 49 characters fit on one line. Longer lines wrap: the next line starts with `↪`,
and `␣` at the end of the broken line means there is a space there. No `␣` means no space.

Write formula lists with `\begin{formulas} \item ... \end{formulas}`, as in `sections/09-formulas.tex`.

For short one-liners, use a table of code and meaning, as in the bit tricks of `sections/02-math.tex`.
Type the code exactly as in C++ (`&`, `^`, `~` and `_` need no backslash). It runs up to `=>`:

```latex
\begin{cheats}[20]{Lowest bits}       % [20]: code column width in characters
  \cheat x & (x - 1) => clear the lowest set bit \\
\end{cheats}
\begin{cheatpairs}{Identities}        % two codes per row, split by ;
  \pair a ^ a = 0 ; a ^ 0 = a \\
\end{cheatpairs}
\begin{cheatlines}{}                  % one code per line; {} = no heading
  \full a + b = (a | b) + (a & b) \\
\end{cheatlines}
```

## Add a diagram

Draw it in `figures/<name>.tex` and add a card to `sections/10-figures.tex`:

```latex
\card{Title}{<name>}{text left of the figure}{full-width text below, or empty}
```

Each quantity has one colour in the drawings and in the formulas: `\Qa` is a blue *a* and the line
style `qa` draws the blue side. The full list is at the top of `config/figures.tex`.
The page is full, so a new card needs another one removed or shortened.

## Change a handle's colour

In `config/team.tex`, wrap the handle in its rank:
`\newbie` `\pupil` `\specialist` `\expert` `\candidatemaster` `\master`.
