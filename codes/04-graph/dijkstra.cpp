const ll INF = 1e18;
vector<pair<ll, ll>> adj[N];
ll par[N];

vector<ll> djk(ll src) {
  vector<ll> dist(N, INF);
  fill(par, par + N, -1);
  priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq;
  dist[src] = 0;
  pq.push({0, src});
  while (pq.size()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;  // stale entry
    for (auto [v, w] : adj[u]) {
      if (dist[v] > d + w) {
        dist[v] = d + w;
        par[v] = u;  // came to v from u
        pq.push({dist[v], v});
      }
    }
  }
  return dist;
}

// path from src to t (call after djk). Empty if unreachable.
vector<ll> getPath(ll t, vector<ll> &dist) {
  vector<ll> path;
  if (dist[t] == INF) return path;
  for (ll v = t; v != -1; v = par[v]) path.push_back(v);
  reverse(path.begin(), path.end());
  return path;
}