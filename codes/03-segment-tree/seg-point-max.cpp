const int N = 3e5 + 9;
ll a[N];
struct ST {
  static const ll inf = 1e18;
  ll t[4 * N];
  void build(int n, int b, int e) {
    if (b == e) {
      t[n] = a[b];
      return;
    }
    int mid = (b + e) >> 1, l = n << 1, r = l | 1;
    build(l, b, mid);
    build(r, mid + 1, e);
    t[n] = max(t[l], t[r]);
  }
  void upd(int n, int b, int e, int i, ll x) {
    if (b > i or e < i) return;
    if (b == e) {
      t[n] = x;
      return;
    }
    int mid = (b + e) >> 1, l = n << 1, r = l | 1;
    upd(l, b, mid, i, x);
    upd(r, mid + 1, e, i, x);
    t[n] = max(t[l], t[r]);
  }
  ll query(int n, int b, int e, int i, int j) {
    if (b > j or e < i) return -inf;
    if (b >= i and e <= j) return t[n];
    int mid = (b + e) >> 1, l = n << 1, r = l | 1;
    return max(query(l, b, mid, i, j),
               query(r, mid + 1, e, i, j));
  }
} st;