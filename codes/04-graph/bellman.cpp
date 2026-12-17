// negCycle = true if a negative cycle is reachable from src
const ll INF = 1e18;
vector<array<ll, 3>> edges;  // {u, v, w}
ll par[N];
bool negCycle;
ll lastUpdated;

vector<ll> bellman(ll src, ll n) {
  vector<ll> dist(n, INF);
  fill(par, par + n, -1);
  dist[src] = 0;
  negCycle = false;
  for (ll i = 0; i < n; i++) {
    lastUpdated = -1;
    for (auto [u, v, w] : edges) {
      if (dist[u] == INF) continue;  // u not reached yet
      if (dist[v] > dist[u] + w) {
        dist[v] = dist[u] + w;
        par[v] = u;
        lastUpdated = v;
      }
    }
    if (lastUpdated == -1) break;     // nothing changed, done early
    if (i == n - 1) negCycle = 1;  // still changing in n-th round
  }
  return dist;
}

// nodes of the negative cycle (call only if negCycle), first = last
vector<ll> getCycle(ll n) {
  ll v = lastUpdated;
  for (ll i = 0; i < n; i++) v = par[v];  // step back n times to land inside the cycle
  vector<ll> cyc;
  for (ll u = v;; u = par[u]) {
    cyc.push_back(u);
    if (u == v && cyc.size() > 1) break;
  }
  reverse(cyc.begin(), cyc.end());
  return cyc;
}