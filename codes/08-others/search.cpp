// first x in [lo, hi] with ok(x), hi + 1 if none
template<class F>
ll firstTrue(ll lo, ll hi, F ok) {
  for (hi++; lo < hi;) {
    ll mid = lo + (hi - lo) / 2;
    ok(mid) ? hi = mid : lo = mid + 1;
  }
  return lo;
}
// x that maximizes a unimodal f on [lo, hi]
template<class F>
double ternary(double lo, double hi, F f) {
  for (int it = 0; it < 100; it++) {
    double d = (hi - lo) / 3;
    double a = lo + d, b = hi - d;
    f(a) < f(b) ? lo = a : hi = b;
  }
  return lo;
}
