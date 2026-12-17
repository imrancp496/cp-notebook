const ll INF = 1e18;
ll adj[N][N];

int n, m;
cin >> n >> m;
for (int i = 0; i < n; i++) {
  for (int j = 0; j < n; j++) adj[i][j] = INF;
}
for (int i = 0; i < m; i++) {
  ll u, v, w;
  cin >> u >> v >> w;
  u--, v--;
  adj[u][v] = min(adj[u][v], w);
  adj[v][u] = min(adj[v][u], w);
}
vector<ll> mn(n, INF);
vector<bool> vis(n, 0);
mn[0] = 0;
ll ans = 0;
bool ok = 1;
for (int it = 0; it < n; it++) {
  int u = -1;  // cheapest node not in tree
  for (int v = 0; v < n; v++) {
    if (vis[v]) continue;
    if (u == -1 or mn[v] < mn[u]) u = v;
  }
  if (mn[u] == INF) {  // disconnected
    ok = 0;
    break;
  }
  vis[u] = 1;
  ans += mn[u];
  for (int v = 0; v < n; v++) {
    if (!vis[v]) mn[v] = min(mn[v], adj[u][v]);
  }
}
if (ok) cout << ans << '\n';
else cout << "IMPOSSIBLE\n";