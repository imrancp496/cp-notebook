struct LCA {
  int LOG, timer = 0;
  vector<int> dep, tin, tout;
  vector<vector<int>> up;

  LCA(const vector<vector<int>> &adj, int root) {
    int n = adj.size();
    LOG = __lg(n) + 1;
    dep.assign(n, 0);
    tin.assign(n, 0);
    tout.assign(n, 0);
    up.assign(LOG, vector<int>(n, root));
    dfs(adj, root, root);
    for (int j = 1; j < LOG; j++) {
      for (int v = 0; v < n; v++) {
        up[j][v] = up[j - 1][up[j - 1][v]];
      }
    }
  }

  void dfs(const vector<vector<int>> &adj, int u, int p) {
    tin[u] = timer++;
    up[0][u] = p;
    for (int v : adj[u]) {
      if (v != p) dep[v] = dep[u] + 1, dfs(adj, v, u);
    }
    tout[u] = timer++;
  }

  bool isanc(int u, int v) {
    return tin[u] <= tin[v] and tout[v] <= tout[u];
  }

  int kth(int u, int k) {
    if (k > dep[u]) return -1;
    for (int j = 0; j < LOG; j++) {
      if (k >> j & 1) u = up[j][u];
    }
    return u;
  }

  int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = kth(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; j--) {
      if (up[j][a] != up[j][b]) {
        a = up[j][a], b = up[j][b];
      }
    }
    return up[0][a];
  }

  int dist(int a, int b) {
    return dep[a] + dep[b] - 2 * dep[lca(a, b)];
  }
};