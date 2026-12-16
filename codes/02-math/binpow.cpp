ll binex(ll a, ll b) {
  a %= mod;
  ll ans = 1;
  while (b) {
    if (b & 1ll) ans = ans * a % mod;
    a = a * a % mod;
    b /= 2;
  }
  return ans;
}