ll xgcd(ll a, ll b, ll &x, ll &y) {
  if (b == 0) {
    x = 1, y = 0;
    return a;
  }
  ll g = xgcd(b, a % b, y, x);
  y -= a / b * x;
  return g;
}
ll modinv(ll a, ll m) {
  // modinv impossible when gcd(a, m) != 1  
  // in that case returns -1
  a %= m; if (a < 0) a += m;
  ll x, y;
  ll g = xgcd(a, m, x, y);
  if (g != 1) return -1;
  return (x % m + m) % m;
}