double lo = 0, hi = 1e9;
int itr = 50;
while (itr--) {
  double mid = (lo + hi) / 2;
  if (check(mid)) hi = mid;
  else lo = mid;
}