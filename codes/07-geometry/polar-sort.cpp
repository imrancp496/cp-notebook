bool half(pt p) {
  return p.y < 0 or (p.y == 0 and p.x < 0);
}
bool polarLess(pt a, pt b) {
  ll ha = half(a), hb = half(b);
  if (ha != hb) return ha < hb;
  ll c = cross(a, b);
  if (c != 0) return c > 0;
  return dot(a, a) < dot(b, b);
}
void polarSort(vector<pt> &v, pt o = {0, 0}) {
  sort(all(v), [&](pt a, pt b) {
    return polarLess(a - o, b - o);
  });
}

vector<int> halfPlaneCount(vector<pt> &v, pt o) {
  int n = v.size();
  vector<int> cnt(n);
  auto at = [&](int t) { return v[t % n] - o; };
  for (int i = 0, lo = 1, hi = 1; i < n; i++) {
    pt a = at(i);
    lo = max(lo, i + 1);
    while (lo < i + n and sameDir(a, at(lo))) lo++;
    hi = max(hi, lo);
    while (hi < i + n and cross(a, at(hi)) > 0) hi++;
    cnt[i] = hi - lo;
  }
  return cnt;
}