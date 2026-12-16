const int N = 1e6 + 5;
ll fact[N], ifact[N]; 

void init() { // call init in main before solve
  fact[0] = 1; // mod has to be prime and >= N
  for (int i = 1; i < N; i++) {
    fact[i] = i * fact[i - 1] % mod;
  }
  ifact[N - 1] = binex(fact[N - 1], mod - 2);
  for (int i = N - 2; i >= 0; i--) {
    ifact[i] = (i + 1) * ifact[i + 1] % mod;
  }
}

ll ncr(ll n, ll r) {
  if (r < 0 || r > n) return 0; 
  return fact[n] * ifact[r] % mod * ifact[n - r] % mod;
}