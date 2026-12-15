// spf[x] = smallest prime factor of x
const int N = 1e6 + 5;
int spf[N];
vector<int> primes;

void sieve() { // O(N)
  for (int i = 2; i < N; i++) {
    if (!spf[i]) spf[i] = i, primes.push_back(i);
    for (int p : primes) {
      if (p > spf[i] || (ll)i * p >= N) break;
      spf[i * p] = p;
    }
  }
}

// {prime, exponent} pairs, O(log x)
vector<pair<int, int>> factorize(int x) {
  vector<pair<int, int>> f;
  while (x > 1) {
    int p = spf[x], c = 0;
    while (x % p == 0) x /= p, c++;
    f.push_back({p, c});
  }
  return f;
}
