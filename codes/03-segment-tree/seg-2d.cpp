struct Seg2D {
  int n, m;
  vector<vector<ll>> t;
  Seg2D(int n, int m) : n(n), m(m), t(2 * n, vector<ll>(2 * m)) {}
  void upd(int x, int y, ll v) {
    x += n, y += m;
    t[x][y] = v;
    for (int j = y; j > 1; j >>= 1) {
      t[x][j >> 1] = t[x][j] + t[x][j ^ 1];
    }
    for (int i = x; i > 1; i >>= 1) {
      for (int j = y; j >= 1; j >>= 1) {
        t[i >> 1][j] = t[i][j] + t[i ^ 1][j];
      }
    }
  }
  ll row(int i, int l, int r) {
    ll s = 0;
    for (l += m, r += m + 1; l < r; l >>= 1, r >>= 1) {
      if (l & 1) s += t[i][l++];
      if (r & 1) s += t[i][--r];
    }
    return s;
  }
  ll query(int x1, int y1, int x2, int y2) {
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    ll s = 0;
    for (int l = x1 + n, r = x2 + n + 1; l < r; l >>= 1, r >>= 1) {
      if (l & 1) s += row(l++, y1, y2);
      if (r & 1) s += row(--r, y1, y2);
    }
    return s;
  }
};