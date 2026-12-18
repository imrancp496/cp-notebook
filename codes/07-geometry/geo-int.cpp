ll dist2(pt a, pt b) { return dot(a - b, a - b); }
bool sameDir(pt a, pt b) {
  return !cross(a, b) and dot(a, b) > 0;
}
bool onSegment(pt a, pt b, pt p) {
  return !orient(a, b, p) and dot(a - p, b - p) <= 0;
}
bool segInter(pt a, pt b, pt c, pt d) {
  int o1 = sgn(orient(a, b, c));
  int o2 = sgn(orient(a, b, d));
  int o3 = sgn(orient(c, d, a));
  int o4 = sgn(orient(c, d, b));
  if (o1 * o2 < 0 and o3 * o4 < 0) return true;
  return onSegment(a, b, c) or onSegment(a, b, d) or
         onSegment(c, d, a) or onSegment(c, d, b);
}
ll area2(vector<pt> &p) {
  ll s = 0;
  for (int i = 0, n = p.size(); i < n; i++) {
    s += cross(p[i], p[(i + 1) % n]);
  }
  return llabs(s);
}
int inPolygon(vector<pt> &p, pt q) {
  int n = p.size(), in = 0;
  for (int i = 0; i < n; i++) {
    pt a = p[i], b = p[(i + 1) % n];
    if (onSegment(a, b, q)) return 2;
    if (a.y > b.y) swap(a, b);
    if (a.y <= q.y and q.y < b.y and orient(a, b, q) > 0) {
      in ^= 1;
    }
  }
  return in;
}