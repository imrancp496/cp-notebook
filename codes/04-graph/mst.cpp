int n, m;
cin >> n >> m;
vector<array<ll, 3>> edg(m);  // {w, u, v}
for (auto &[w, u, v] : edg) {
  cin >> u >> v >> w;
  u--, v--;
}
sort(edg.begin(), edg.end());  // rbegin/rend for max spanning tree
DSU d(n);
vector<array<ll, 3>> chosen;
ll ans = 0, cnt = 0;
for (auto &[w, u, v] : edg) {
  if (d.unite(u, v)) {
    ans += w;
    chosen.push_back({w, u, v});
    if (++cnt == n - 1) break;
  }
}
if (cnt == n - 1) cout << ans << '\n';
else cout << "IMPOSSIBLE\n";  // disconnected