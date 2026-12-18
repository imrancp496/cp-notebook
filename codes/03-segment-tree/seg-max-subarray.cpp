struct MaxSubSeg {
  static const ll NONE = LLONG_MIN;
  struct node {
    ll sum = 0, pfs = 0, suf = 0, sub = 0;
  };
  int n;
  vector<node> st;
  vector<ll> lz;
  MaxSubSeg(int n) : n(n), st(4 * n), lz(4 * n, NONE) {}
  static node merge(const node &L, const node &R) {
    node res;
    res.sum = L.sum + R.sum;
    res.pfs = max(L.pfs, L.sum + R.pfs);
    res.suf = max(R.suf, R.sum + L.suf);
    res.sub = max({L.sub, R.sub, L.suf + R.pfs});
    return res;
  }
  void apply(int p, int s, int e, ll x) {
    st[p].sum = x * (e - s + 1);
    st[p].sub = st[p].suf = st[p].pfs = x > 0 ? st[p].sum : x;
    lz[p] = x;
  }
  void push(int p, int s, int e) {
    if (lz[p] == NONE) return;
    int m = (s + e) / 2;
    apply(2 * p, s, m, lz[p]);
    apply(2 * p + 1, m + 1, e, lz[p]);
    lz[p] = NONE;
  }
  void update(int l, int r, ll x, int p, int s, int e) {
    if (r < s or e < l) return;
    if (l <= s and e <= r) return apply(p, s, e, x);
    push(p, s, e);
    int m = (s + e) / 2;
    update(l, r, x, 2 * p, s, m);
    update(l, r, x, 2 * p + 1, m + 1, e);
    st[p] = merge(st[2 * p], st[2 * p + 1]);
  }
  node query(int l, int r, int p, int s, int e) {
    if (l <= s and e <= r) return st[p];
    push(p, s, e);
    int m = (s + e) / 2;
    if (r <= m) return query(l, r, 2 * p, s, m);
    if (l > m) return query(l, r, 2 * p + 1, m + 1, e);
    return merge(query(l, r, 2 * p, s, m),
                 query(l, r, 2 * p + 1, m + 1, e));
  }
  void update(int l, int r, ll x) { update(l, r, x, 1, 0, n - 1); }
  node query(int l, int r) { return query(l, r, 1, 0, n - 1); }
};