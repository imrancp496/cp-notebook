struct BIT { // 1-indexed
  int n;
  vector<ll> t;
  BIT(int n) : n(n), t(n + 1) {}
  void add(int i, ll v) {
    for (; i <= n; i += i & -i) t[i] += v;
  }
  ll sum(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
  }
  ll sum(int l, int r) {
    return sum(r) - sum(l - 1);
  }
};
