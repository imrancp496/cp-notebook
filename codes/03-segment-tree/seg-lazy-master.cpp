struct LazySegTree {
  int n;
  vector<ll> t, add, asg;
  vector<bool> has;
  void init(int n_) {
    n = 1;
    while (n < n_) n *= 2;
    t.assign(2 * n, 0), add.assign(2 * n, 0);
    asg.assign(2 * n, 0), has.assign(2 * n, false);
  }
  void build(vector<ll> &a, int x, int lx, int rx) {
    if (rx - lx == 1) {
      if (lx < (int)a.size()) t[x] = a[lx];
      return;
    }
    int m = (lx + rx) / 2;
    build(a, 2 * x + 1, lx, m);
    build(a, 2 * x + 2, m, rx);
    t[x] = t[2 * x + 1] + t[2 * x + 2];
  }
  void build(vector<ll> &a) { build(a, 0, 0, n); }
  void applyAsg(int x, int lx, int rx, ll v) {
    t[x] = v * (rx - lx);
    asg[x] = v, has[x] = true, add[x] = 0;
  }
  void applyAdd(int x, int lx, int rx, ll v) {
    t[x] += v * (rx - lx);
    add[x] += v;
  }
  void push(int x, int lx, int rx) {
    int m = (lx + rx) / 2;
    if (has[x]) {
      applyAsg(2 * x + 1, lx, m, asg[x]);
      applyAsg(2 * x + 2, m, rx, asg[x]);
      has[x] = false;
    }
    if (add[x]) {
      applyAdd(2 * x + 1, lx, m, add[x]);
      applyAdd(2 * x + 2, m, rx, add[x]);
      add[x] = 0;
    }
  }
  void update(int l, int r, ll v, int type, int x, int lx, int rx) {
    if (lx >= r or l >= rx) return;
    if (lx >= l and rx <= r) {
      type ? applyAsg(x, lx, rx, v) : applyAdd(x, lx, rx, v);
      return;
    }
    push(x, lx, rx);
    int m = (lx + rx) / 2;
    update(l, r, v, type, 2 * x + 1, lx, m);
    update(l, r, v, type, 2 * x + 2, m, rx);
    t[x] = t[2 * x + 1] + t[2 * x + 2];
  }
  void update(int l, int r, ll v, int type) {
    update(l, r, v, type, 0, 0, n);
  }
  ll query(int l, int r, int x, int lx, int rx) {
    if (lx >= r or l >= rx) return 0;
    if (lx >= l and rx <= r) return t[x];
    push(x, lx, rx);
    int m = (lx + rx) / 2;
    return query(l, r, 2 * x + 1, lx, m) +
           query(l, r, 2 * x + 2, m, rx);
  }
  ll query(int l, int r) { return query(l, r, 0, 0, n); }
};