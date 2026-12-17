bool isPrime(ll n) {
  if (n < 2) return 0;
  for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) if (n % p == 0) return n == p;
  ll d = n - 1; 
  ll s = __builtin_ctzll(d); d >>= s;
  for (ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
    ll x = binex(a, d, n);
    if (x == 0 or x == 1 or x == n - 1) continue;
    bool ok = 0;
    for (ll r = 1; r < s and !ok; r++) x = (i128)x * x % n, ok = (x == n - 1);
    if (!ok) return 0;
  }
  return 1;
}