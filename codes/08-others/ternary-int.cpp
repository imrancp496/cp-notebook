int lo = 0, hi = n - 1;
while (lo < hi) {
  int mid = (lo + hi) / 2;
  if (f(mid) < f(mid + 1)) lo = mid + 1;
  else hi = mid;
}