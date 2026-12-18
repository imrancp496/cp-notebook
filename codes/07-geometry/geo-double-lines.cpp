typedef long double T;
const T PI = acosl(-1);
T norm(P a) { return sqrtl(dot(a, a)); }
T dist(P a, P b) { return norm(a - b); }
P perp(P a) { return {-a.y, a.x}; }
P rot(P a, T th) {
  T c = cosl(th), s = sinl(th);
  return {a.x * c - a.y * s, a.x * s + a.y * c};
}
T angle(P a, P b) {
  T c = dot(a, b) / norm(a) / norm(b);
  return acosl(max((T)-1, min((T)1, c)));
}
P proj(P a, P b, P p) {
  return a + (b - a) * (dot(p - a, b - a) / dot(b - a, b - a));
}
P reflect(P a, P b, P p) { return proj(a, b, p) * 2 - p; }
T distLine(P a, P b, P p) {
  return fabsl(orient(a, b, p)) / dist(a, b);
}
T distSeg(P a, P b, P p) {
  if (a == b) return dist(a, p);
  if (sgn(dot(p - a, b - a)) < 0) return dist(p, a);
  if (sgn(dot(p - b, a - b)) < 0) return dist(p, b);
  return distLine(a, b, p);
}
bool onSeg(P a, P b, P p) {
  return !sgn(orient(a, b, p)) and sgn(dot(a - p, b - p)) <= 0;
}
int lineInter(P a, P b, P c, P d, P &r) {
  T den = cross(b - a, d - c);
  if (!sgn(den)) return sgn(orient(a, b, c)) ? 0 : 2;
  r = a + (b - a) * (cross(c - a, d - c) / den);
  return 1;
}
vector<P> segInter(P a, P b, P c, P d) {
  T oa = orient(c, d, a), ob = orient(c, d, b);
  T oc = orient(a, b, c), od = orient(a, b, d);
  if (sgn(oa) * sgn(ob) < 0 and sgn(oc) * sgn(od) < 0) {
    return {(a * ob - b * oa) / (ob - oa)};
  }
  vector<P> s;
  auto add = [&](P p) {
    for (P q : s) {
      if (q == p) return;
    }
    s.push_back(p);
  };
  if (onSeg(c, d, a)) add(a);
  if (onSeg(c, d, b)) add(b);
  if (onSeg(a, b, c)) add(c);
  if (onSeg(a, b, d)) add(d);
  return s;
}
T segSegDist(P a, P b, P c, P d) {
  if (!segInter(a, b, c, d).empty()) return 0;
  return min({distSeg(a, b, c), distSeg(a, b, d),
              distSeg(c, d, a), distSeg(c, d, b)});
}