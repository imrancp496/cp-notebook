ll nod(ll n) {
  ll res = 1;
  for (ll i = 0; i < primes.size() and 1ll * primes[i] * primes[i] <= n; i++) {
    if (n % primes[i] == 0) {
      ll p = 0;
      while (n % primes[i] == 0) {
        n /= primes[i];
        p++;
      }
      res *= ++p;
    }
  }
  if (n != 1) res *= 2;
  return res;
}

ll sod(ll n) {
  ll res = 1;
  for (int i = 0; i < primes.size() and 1ll * primes[i] * primes[i] <= n; i++) {
    if (n % primes[i] == 0) {
      ll sum = 1, p = 1;
      while (n % primes[i] == 0) {
        n /= primes[i];
        p *= primes[i];
        sum += p;
      }
      res *= sum;
    }
  }
  if (n != 1) res *= (n + 1);
  return res;
}