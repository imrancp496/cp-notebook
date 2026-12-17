struct DSU {
  int comps;
  vector<int> par, sz;
  DSU(int n) : comps(n), par(n), sz(n, 1) {
    iota(par.begin(), par.end(), 0);
  }

  // use find(u) to get the root of u, not par[u]
  int find(int u) {
    while (par[u] != u) {
      par[u] = par[par[u]];
      u = par[u];
    }
    return u;
  }
  
  bool unite(int u, int v) {
    u = find(u), v = find(v);
    if (u == v) return false;
    if (sz[u] < sz[v]) swap(u, v);
    par[v] = u;
    sz[u] += sz[v];
    comps--;
    return true;
  }

  int size(int u) { 
    return sz[find(u)];
  }

  bool same(int u, int v) { 
    return find(u) == find(v); 
  }
};