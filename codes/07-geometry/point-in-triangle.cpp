bool strictlyInside(pt a, pt b, pt c, pt d) {
  ll s1 = orient(b, c, a), s2 = orient(c, d, a);
  ll s3 = orient(d, b, a);
  return (s1 > 0 and s2 > 0 and s3 > 0) or
         (s1 < 0 and s2 < 0 and s3 < 0);
}