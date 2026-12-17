const ll INF = 1e18;
ll adj[N][N];

void floyd(int n) {
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (adj[i][k] < INF and adj[k][j] < INF) {
          adj[i][j] = min(adj[i][j], adj[i][k] + adj[k][j]);
        }
      }
    }
  }
}

bool hasNegCycle(int n) {
  for (int i = 0; i < n; i++) {
    if (adj[i][i] < 0) return true;
  }
  return false;
}