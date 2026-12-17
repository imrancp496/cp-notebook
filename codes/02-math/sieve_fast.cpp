const int N = 1e8 + 5;
bitset<N> isp;
vector<int> primes = {2};

void sieve_fast() { // O(N log log N)
  isp.set();
  isp[0] = isp[1] = 0;
  for (ll i = 3; i * i < N; i += 2) {
    if (!isp[i]) continue;
    for (ll j = i * i; j < N; j += 2 * i) {
      isp[j] = 0;
    }
  }
  for (ll i = 3; i < N; i += 2) {
    if (isp[i]) primes.push_back(i);
    // isp[i] = 1 for all even keep in mind
  }
}