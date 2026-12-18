double lo = 0, hi = 1e9;
int itr = 50;
while (itr--) {
  double mid1 = lo + (hi - lo) / 3;
  double mid2 = hi - (hi - lo) / 3;
  if (f(mid1) < f(mid2)) lo = mid1;
  else hi = mid2;
}