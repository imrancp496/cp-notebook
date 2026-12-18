vector<pt> convexHull(vector<pt> p, bool kc = 0) {
  sort(all(p));
  p.erase(unique(all(p)), p.end());
  int n = p.size(), m = 0;
  if (n < 3) return p;
  vector<pt> h(2 * n);
  auto bad = [&](int i) {
    ll a = orient(h[m - 2], h[m - 1], p[i]);
    return kc ? a < 0 : a <= 0;
  };
  for (int i = 0; i < n; ++i) {
    while (m > 1 and bad(i)) --m;
    h[m++] = p[i];
  }
  for (int i = n - 2, j = m + 1; i >= 0; --i) {
    while (m >= j and bad(i)) --m;
    h[m++] = p[i];
  }
  h.resize(min(m - 1, n));
  return h;
}
ll hullArea2(vector<pt> &h) {
  ll s = 0;
  for (int i = 0, n = h.size(); i < n; i++) {
    int j = (i + 1) % n;
    s += h[i].x * h[j].y - h[j].x * h[i].y;
  }
  return llabs(s);
}
bool inConvex(vector<pt> &h, pt q) {
  int n = h.size();
  if (n < 3) return false;
  if (orient(h[0], h[1], q) < 0) return false;
  if (orient(h[0], h[n - 1], q) > 0) return false;
  int lo = 1, hi = n - 1;
  while (hi - lo > 1) {
    int mid = (lo + hi) / 2;
    if (orient(h[0], h[mid], q) >= 0) lo = mid;
    else hi = mid;
  }
  return orient(h[lo], h[lo + 1], q) >= 0;
}
ll hullDiameter2(vector<pt> &h) {
  int n = h.size();
  auto d2 = [](pt a, pt b) {
    ll dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
  };
  if (n == 1) return 0;
  if (n == 2) return d2(h[0], h[1]);
  ll best = 0;
  for (int i = 0, j = 1; i < n; i++) {
    int ni = (i + 1) % n;
    while (abs(orient(h[i], h[ni], h[(j + 1) % n])) >
           abs(orient(h[i], h[ni], h[j]))) {
      j = (j + 1) % n;
    }
    best = max(best, d2(h[i], h[j]));
    best = max(best, d2(h[ni], h[j]));
  }
  return best;
}