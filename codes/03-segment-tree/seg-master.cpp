struct SegTree {
  using T = ll;
  static constexpr T NEUTRAL = 0;
  static T combine(T a, T b) { return a + b; }
  int n;
  vector<T> t;
  void init(int n_) {
    n = 1;
    while (n < n_) n *= 2;
    t.assign(2 * n, NEUTRAL);
  }
  void build(vector<T> &a, int x, int lx, int rx) {
    if (rx - lx == 1) {
      if (lx < (int)a.size()) t[x] = a[lx];
      return;
    }
    int m = (lx + rx) / 2;
    build(a, 2 * x + 1, lx, m);
    build(a, 2 * x + 2, m, rx);
    t[x] = combine(t[2 * x + 1], t[2 * x + 2]);
  }
  void build(vector<T> &a) { build(a, 0, 0, n); }
  void set(int i, T v, int x, int lx, int rx) {
    if (rx - lx == 1) {
      t[x] = v;
      return;
    }
    int m = (lx + rx) / 2;
    if (i < m) set(i, v, 2 * x + 1, lx, m);
    else set(i, v, 2 * x + 2, m, rx);
    t[x] = combine(t[2 * x + 1], t[2 * x + 2]);
  }
  void set(int i, T v) { set(i, v, 0, 0, n); }
  T query(int l, int r, int x, int lx, int rx) {
    if (lx >= r or l >= rx) return NEUTRAL;
    if (lx >= l and rx <= r) return t[x];
    int m = (lx + rx) / 2;
    return combine(query(l, r, 2 * x + 1, lx, m),
                   query(l, r, 2 * x + 2, m, rx));
  }
  T query(int l, int r) { return query(l, r, 0, 0, n); }
  int firstGreater(int l, int r, T k, int x, int lx, int rx) {
    if (lx >= r or l >= rx or t[x] <= k) return -1;
    if (rx - lx == 1) return lx;
    int m = (lx + rx) / 2;
    int res = firstGreater(l, r, k, 2 * x + 1, lx, m);
    return res != -1 ? res : firstGreater(l, r, k, 2 * x + 2, m, rx);
  }
  int firstGreater(int l, int r, T k) {
    return firstGreater(l, r, k, 0, 0, n);
  }
  int kth(T k) {
    if (t[0] < k) return -1;
    int x = 0, lx = 0, rx = n;
    while (rx - lx > 1) {
      int m = (lx + rx) / 2;
      if (t[2 * x + 1] >= k) x = 2 * x + 1, rx = m;
      else k -= t[2 * x + 1], x = 2 * x + 2, lx = m;
    }
    return lx;
  }
};