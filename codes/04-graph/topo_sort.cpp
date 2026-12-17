int n, m; cin >> n >> m;
vector<int> adj[n];
vector<int> in(n, 0), ans;
for (int i = 0; i < m; i++) {
  int u, v; cin >> u >> v;
  u--, v--;
  adj[u].push_back(v);
  in[v]++;
}
queue<int> q;
for (int i = 0; i < n; i++) {
  if (!in[i]) q.push(i);
}
while (!q.empty()) {
  int u = q.front();
  q.pop();
  ans.push_back(u);
  for (auto v : adj[u]) {
    if (--in[v] == 0) q.push(v);
  }
}