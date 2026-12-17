ll legend(ll n, ll p) {
  ll res = 0;
  while (n) {
    n /= p;
    res += n;
  }
  return res;
}