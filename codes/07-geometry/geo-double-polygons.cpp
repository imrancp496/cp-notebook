T polyArea(vector<P> &p) {
  T s = 0;
  for (int i = 0, n = p.size(); i < n; i++) {
    s += cross(p[i], p[(i + 1) % n]);
  }
  return s / 2;
}
P centroid(vector<P> &p) {
  P c(0, 0);
  T A = 0;
  for (int i = 0, n = p.size(); i < n; i++) {
    P a = p[i], b = p[(i + 1) % n];
    T w = cross(a, b);
    c = c + (a + b) * w, A += w;
  }
  return c / (3 * A);
}
vector<P> polyCut(vector<P> &p, P a, P b) {
  vector<P> res;
  for (int i = 0, n = p.size(); i < n; i++) {
    P c = p[i], d = p[(i + 1) % n];
    T s1 = orient(a, b, c), s2 = orient(a, b, d);
    if (sgn(s1) >= 0) res.push_back(c);
    if (sgn(s1) * sgn(s2) < 0) {
      P r;
      lineInter(a, b, c, d, r);
      res.push_back(r);
    }
  }
  return res;
}