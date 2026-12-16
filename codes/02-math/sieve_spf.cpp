const int N = 1e7 + 5;
bitset<N> isp;
vector<int> primes, spf(N);

void sieve() { // O(N log log N)
  isp.set();
  isp[0] = isp[1] = 0;
  iota(spf.begin(), spf.end(), 0);
  for (ll i = 2; i * i < N; i++) {
    if (!isp[i]) continue;
    for (ll j = i * i; j < N; j += i) {
      isp[j] = 0;
      if (spf[j] == j) spf[j] = i;
    }
  }
  for (ll i = 2; i < N; i++) {
    if (isp[i]) primes.push_back(i);
  }
}

vector<int> primeFact(int n) { // O(log n)
  vector<int> v;
  while (n != 1) {
    v.push_back(spf[n]);
    n /= spf[n];
  }
  return v;
}