int n, w[N];
vector<int> adj[N];
ll dp[N][2];

void dfs(int u, int p) {
  dp[u][0] = 0;
  dp[u][1] = w[u];
  for (int v : adj[u]) {
    if (v == p) continue;
    dfs(v, u);
    dp[u][0] += max(dp[v][0], dp[v][1]);
    dp[u][1] += dp[v][0];
  }
}

ll sub[N], down[N], ans[N];

void dfs1(int u, int p) {
  sub[u] = 1;
  down[u] = 0;
  for (int v : adj[u]) {
    if (v == p) continue;
    dfs1(v, u);
    sub[u] += sub[v];
    down[u] += down[v] + sub[v];
  }
}

void dfs2(int u, int p) {
  for (int v : adj[u]) {
    if (v == p) continue;
    ans[v] = ans[u] - sub[v] + (n - sub[v]);
    dfs2(v, u);
  }
}