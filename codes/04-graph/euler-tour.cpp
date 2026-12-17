int n, timer;
vector<int> adj[N];
int tin[N], tout[N], flat[N];

void dfs(int u, int p) {
  tin[u] = timer;
  flat[timer++] = u;
  for (int v : adj[u]) {
    if (v == p) continue;
    dfs(v, u);
  }
  tout[u] = timer - 1;
}