// needs cross(); the border counts as inside
bool inTriangle(P a, P b, P c, P p) {
  ll x = cross(a, b, p);
  ll y = cross(b, c, p);
  ll z = cross(c, a, p);
  bool neg = x < 0 || y < 0 || z < 0;
  bool pos = x > 0 || y > 0 || z > 0;
  return !(neg && pos);
}
