ll cur = 0, res = LLONG_MIN;
for (ll i : a) {
  cur = max(i, i + cur);
  res = max(cur, res);
}