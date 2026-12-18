const long double EPS = 1e-9;
template<class X> int sgn(X v) {
  if constexpr (is_integral_v<X>) return (v > 0) - (v < 0);
  else return (v > EPS) - (v < -EPS);
}
template<class X> struct Pt {
  X x, y;
  Pt(X x = 0, X y = 0) : x(x), y(y) {}
  Pt operator+(Pt o) const { return {x + o.x, y + o.y}; }
  Pt operator-(Pt o) const { return {x - o.x, y - o.y}; }
  Pt operator*(X k) const { return {x * k, y * k}; }
  Pt operator/(X k) const { return {x / k, y / k}; }
  bool operator==(Pt o) const {
    return !sgn(x - o.x) and !sgn(y - o.y);
  }
  bool operator<(Pt o) const {
    return x != o.x ? x < o.x : y < o.y;
  }
};
template<class X>
X dot(Pt<X> a, Pt<X> b) { return a.x * b.x + a.y * b.y; }
template<class X>
X cross(Pt<X> a, Pt<X> b) { return a.x * b.y - a.y * b.x; }
template<class X>
X orient(Pt<X> a, Pt<X> b, Pt<X> c) {
  return cross(b - a, c - a);
}
using pt = Pt<ll>;
using P = Pt<long double>;