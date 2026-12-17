ll binex(ll a, ll b, ll mod = ::mod) {
  a %= mod; if (a < 0) a += mod;
  ll res = 1 % mod;
  while (b > 0) {
    if (b & 1) res = (i128)res * a % mod;
    a = (i128)a * a % mod;
    b >>= 1;
  } // use i128 when mod is large ~1e18
  return res;
}