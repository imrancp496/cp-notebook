vector<P> circleLine(P c, T r, P a, P b) {
  P h = proj(a, b, c);
  T d2 = r * r - dot(h - c, h - c);
  if (sgn(d2) < 0) return {};
  P u = (b - a) / norm(b - a);
  if (!sgn(d2)) return {h};
  T t = sqrtl(max((T)0, d2));
  return {h - u * t, h + u * t};
}
vector<P> circleSeg(P c, T r, P a, P b) {
  vector<P> res;
  for (P p : circleLine(c, r, a, b)) {
    if (onSeg(a, b, p)) res.push_back(p);
  }
  return res;
}
vector<P> circleCircle(P c1, T r1, P c2, T r2) {
  T d = dist(c1, c2);
  if (!sgn(d) or sgn(d - r1 - r2) > 0) return {};
  if (sgn(d - fabsl(r1 - r2)) < 0) return {};
  T a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
  T h = sqrtl(max((T)0, r1 * r1 - a * a));
  P m = c1 + (c2 - c1) * (a / d);
  P v = perp(c2 - c1) * (h / d);
  if (!sgn(h)) return {m};
  return {m - v, m + v};
}
vector<P> tangents(P c, T r, P p) {
  T d2 = dot(p - c, p - c);
  if (sgn(d2 - r * r) < 0) return {};
  if (!sgn(d2 - r * r)) return {p};
  P m = c + (p - c) * (r * r / d2);
  P v = perp(p - c) * (r * sqrtl(d2 - r * r) / d2);
  return {m - v, m + v};
}
T circleInterArea(P c1, T r1, P c2, T r2) {
  T d = dist(c1, c2), m = min(r1, r2);
  if (sgn(d - r1 - r2) >= 0) return 0;
  if (sgn(d - fabsl(r1 - r2)) <= 0) return PI * m * m;
  T a1 = acosl((d * d + r1 * r1 - r2 * r2) / (2 * d * r1));
  T a2 = acosl((d * d + r2 * r2 - r1 * r1) / (2 * d * r2));
  return r1 * r1 * (a1 - sinl(2 * a1) / 2) +
         r2 * r2 * (a2 - sinl(2 * a2) / 2);
}
P circumcenter(P a, P b, P c) {
  P B = b - a, C = c - a;
  T D = 2 * cross(B, C);
  return a + P(C.y * dot(B, B) - B.y * dot(C, C),
               B.x * dot(C, C) - C.x * dot(B, B)) / D;
}
pair<P, T> mec(vector<P> p) {
  shuffle(all(p), mt19937(7));
  P c = p[0];
  T r = 0;
  auto out = [&](P q) { return sgn(dist(c, q) - r) > 0; };
  int n = p.size();
  for (int i = 0; i < n; i++) {
    if (!out(p[i])) continue;
    c = p[i], r = 0;
    for (int j = 0; j < i; j++) {
      if (!out(p[j])) continue;
      c = (p[i] + p[j]) / 2, r = dist(c, p[i]);
      for (int k = 0; k < j; k++) {
        if (!out(p[k])) continue;
        c = circumcenter(p[i], p[j], p[k]);
        r = dist(c, p[i]);
      }
    }
  }
  return {c, r};
}