struct LCA { // build O(n log n), query O(log n)
  using G = vector<vector<int>>;
  int LOG;
  vector<int> dep;
  vector<vector<int>> up;
  LCA(const G& g, int root) {
    LOG = __lg(g.size()) + 1;
    dep.assign(g.size(), 0);
    up.assign(LOG, vector<int>(g.size(), root));
    dfs(g, root, root);
    for (int j = 1; j < LOG; j++)
      for (int v = 0; v < (int)g.size(); v++)
        up[j][v] = up[j - 1][up[j - 1][v]];
  }
  void dfs(const G& g, int u, int p) {
    up[0][u] = p;
    for (int v : g[u]) if (v != p)
      dep[v] = dep[u] + 1, dfs(g, v, u);
  }
  // k-th ancestor, root if k > depth
  int kth(int u, int k) {
    k = min(k, dep[u]);
    for (int j = 0; j < LOG; j++)
      if (k >> j & 1) u = up[j][u];
    return u;
  }
  int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = kth(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; j--)
      if (up[j][a] != up[j][b])
        a = up[j][a], b = up[j][b];
    return up[0][a];
  }
  int dist(int a, int b) {
    return dep[a] + dep[b] - 2 * dep[lca(a, b)];
  }
};
