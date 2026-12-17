using mat = vector<vector<ll>>;

mat mul(const mat &a, const mat &b) {
  int n = a.size(), m = b[0].size(), k = b.size();
  mat c(n, vector<ll>(m, 0));
  for (int i = 0; i < n; i++) {
    for (int t = 0; t < k; t++) {
      if (a[i][t] == 0) continue;
      for (int j = 0; j < m; j++) {
        c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % mod;
      }
    }
  }
  return c;
}

mat ident(int n) {
  mat id(n, vector<ll>(n, 0));
  for (int i = 0; i < n; i++) id[i][i] = 1;
  return id;
}

mat matex(mat a, ll p) {
  mat res = ident(a.size());
  while (p > 0) {
    if (p & 1) res = mul(res, a);
    a = mul(a, a);
    p /= 2;
  }
  return res;
}