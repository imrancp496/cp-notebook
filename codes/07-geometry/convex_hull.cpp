// O(n log n), CCW, no collinear points
using P = pair<ll, ll>;
ll cross(P a, P b, P c) {
  auto [ax, ay] = a;
  auto [bx, by] = b;
  auto [cx, cy] = c;
  return (bx-ax) * (cy-ay) - (by-ay) * (cx-ax);
}
vector<P> convexHull(vector<P> p) {
  sort(all(p));
  p.erase(unique(all(p)), p.end());
  int n = p.size(), k = 0;
  if (n < 3) return p;
  vector<P> h(2 * n);
  auto add = [&](P q, int lo) {
    while (k >= lo &&
           cross(h[k-2], h[k-1], q) <= 0) k--;
    h[k++] = q;
  };
  for (int i = 0; i < n; i++) add(p[i], 2);
  for (int i = n - 2, lo = k + 1; i >= 0; i--)
    add(p[i], lo);
  h.resize(k - 1);
  return h;
}
