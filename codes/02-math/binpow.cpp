// O(log e)
ll power(ll b, ll e, ll m = MOD) {
  ll r = 1 % m;
  b %= m;
  if (b < 0) b += m;
  for (; e > 0; e >>= 1) {
    if (e & 1) r = (__int128)r * b % m;
    b = (__int128)b * b % m;
  }
  return r;
}
