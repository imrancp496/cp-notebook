// needs power(); MOD must be prime and > MX
const int MX = 1e6 + 5;
ll fact[MX], inv[MX];

void init() {
  fact[0] = 1;
  for (int i = 1; i < MX; i++)
    fact[i] = fact[i - 1] * i % MOD;
  inv[MX - 1] = power(fact[MX - 1], MOD - 2);
  for (int i = MX - 1; i > 0; i--)
    inv[i - 1] = inv[i] * i % MOD;
}
ll nCr(int n, int r) {
  if (r < 0 || r > n) return 0;
  ll d = inv[r] * inv[n - r] % MOD;
  return fact[n] * d % MOD;
}
