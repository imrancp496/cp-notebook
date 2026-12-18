int n, cost[20][20], A[20][20];
int dp[1 << 20][20], g[1 << 20];

int tsp() {
  if (n == 1) return 0;
  for (int m = 0; m < (1 << n); m++) {
    for (int i = 0; i < n; i++) dp[m][i] = INT_MAX;
  }
  dp[1][0] = 0;
  for (int mask = 1; mask < (1 << n); mask++) {
    for (int u = 0; u < n; u++) {
      if (!(mask >> u & 1) or dp[mask][u] == INT_MAX) continue;
      for (int v = 0; v < n; v++) {
        if (mask >> v & 1) continue;
        int nm = mask | (1 << v);
        dp[nm][v] = min(dp[nm][v], dp[mask][u] + cost[u][v]);
      }
    }
  }
  int full = (1 << n) - 1, ans = INT_MAX;
  for (int i = 1; i < n; i++) ans = min(ans, dp[full][i] + cost[i][0]);
  return ans;
}

int assignment() {
  for (int m = 0; m < (1 << n); m++) g[m] = INT_MAX;
  g[0] = 0;
  for (int mask = 0; mask < (1 << n) - 1; mask++) {
    int i = __builtin_popcount(mask);
    for (int j = 0; j < n; j++) {
      if (mask >> j & 1) continue;
      int nm = mask | (1 << j);
      g[nm] = min(g[nm], g[mask] + A[i][j]);
    }
  }
  return g[(1 << n) - 1];
}