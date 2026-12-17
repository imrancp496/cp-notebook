vector<ll> seg_sieve(ll l, ll r) {
  vector<bool> isp(r - l + 1, 1);
  for (ll p : primes) {
    if (p * p > r) break;
    for (ll j = max(p * p, (l + p - 1) / p * p); j <= r; j += p) {
      isp[j - l] = 0;
    }
  }
  vector<ll> res;
  for (ll i = max(l, 2ll); i <= r; i++) {
    if (isp[i - l]) res.push_back(i);
  }
  return res;
}