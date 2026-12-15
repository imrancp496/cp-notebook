// single-line comment
/* multi-line
   comment */
/// doc comment, TODO: and FIXME: notes

// ---- preprocessor ----
#include <bits/stdc++.h>
#include "debug.h"
#pragma GCC optimize("O3")
#define sz(x) (int)(x).size()
#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << x << endl
#else
#define dbg(x)
#endif

// ---- namespaces, aliases, constants ----
using namespace std;
namespace geo { const double PI = acos(-1.0); }
using ll = long long;
typedef pair<int, int> pii;
#define ld long double
#define pb push_back
#define rep(i, n) for (int i = 0; i < n; i++)
const int MOD = 1e9 + 7;
constexpr int N = 200'005;
static int cnt[N]; extern int shared_value;

// ---- built-in types ----
bool b1 = true, b2 = false;
char c1 = 'a', c2 = '\n';
short s1 = -1; int i1 = 42;
unsigned int u1 = 42u;
long l1 = 42L; long long ll1 = 42LL;
float f1 = 1.5f; double d1 = 3.14, d2 = 1e-9;
size_t st = 10; int64_t i64 = 1;
__int128 big = 1; int* ptr = nullptr;
int hex_n = 0xFF, bin_n = 0b1010, oct_n = 017;

// ---- strings ----
string str = "text with \"escape\" \t %d\n";
string raw = R"(raw \n string)";
const char* cs = "C string";

// ---- enum, struct, class ----
enum Color { RED, GREEN = 5 };
enum class Dir : int { Up, Down };

struct Point {
  ll x = 0, y = 0;
  Point operator+(const Point& o) const {
    return {x + o.x, y + o.y};
  }
  bool operator<(const Point& o) const {
    return tie(x, y) < tie(o.x, o.y);
  }
};

class Shape {
 public:
  explicit Shape(string n) : name(move(n)) {}
  virtual ~Shape() = default;
  virtual double area() const = 0;
  static int count();
 protected:
  string name;
 private:
  mutable int calls = 0;
  friend class Circle;
};

class Circle final : public Shape {
  double r;
 public:
  Circle(double r) : Shape("circle"), r(r) {}
  double area() const override {
    this->calls++;
    return geo::PI * r * r;
  }
};

// ---- templates ----
template<class T, int K = 2>
struct Box { T val[K]; };
template<typename T>
inline T maxOf(const T& a, const T& b) {
  return a > b ? a : b;
}

// ---- functions and calls ----
void noReturn() {}
int add(int a, int b) { return a + b; }
ll mul(ll a, ll b) { return a * b % MOD; }
vector<int> build(int n) {
  vector<int> v(n);
  iota(v.begin(), v.end(), 1);
  return v;
}
[[nodiscard]] auto twice(int x) -> int {
  return 2 * x;
}

// ---- control flow ----
int control(int n) {
  if (n < 0) return -1;
  else if (n == 0) n++;
  else n--;
  for (int i = 0; i < n; i++) {
    if (i % 2) continue;
    if (i > 10) break;
  }
  while (n > 100) n /= 2;
  do { n++; } while (n < 5);
  switch (n) {
    case 1: return 10;
    case 'x': break;
    default: goto done;
  }
done:
  return n;
}

// ---- operators ----
int ops(int a, int b) {
  a += b; a -= b; a *= 2; a <<= 1; a >>= 1;
  a = (a & b) | (a ^ b) | ~a;
  bool ok = (a == b || a != b) && !(a >= b);
  return ok and not (a <= b);
}

// ---- exceptions, memory, casts ----
void memory() {
  try {
    throw runtime_error("bad");
  } catch (const exception& e) {
    cerr << e.what() << endl;
  }
  int* p = new int(5); delete p;
  double d = static_cast<double>(7) / 2;
  static_assert(sizeof(int) == 4, "int size");
  (void)d;
}

// ---- STL, lambda, I/O, wrapped line ----
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ld ratio = (ld)1 / 3, top = INT_MAX;
  rep(i, 3) ratio += i;
  map<string, vector<pii>> mp;
  mp["key"].pb({1, 2});
  for (const auto& [key, val] : mp)
    cout << key << ' ' << sz(val) << '\n';
  auto cmp = [&](int a, int b) { return a > b; };
  priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
  set<Point> points;
  printf("%d %.2f\n", add(1, 2), Circle(2).area());
  assert(__builtin_popcount(7) == 3);
  return 0;
}
