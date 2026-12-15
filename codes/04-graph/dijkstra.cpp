// O((V + E) log V), g[u] = {v, w}, w >= 0
const ll INF = 4e18;
using Graph = vector<vector<pair<int, ll>>>;
vector<ll> dijkstra(int s, const Graph& g) {
  vector<ll> d(g.size(), INF);
  using S = pair<ll, int>; // {distance, node}
  priority_queue<S, vector<S>, greater<>> pq;
  pq.push({d[s] = 0, s});
  while (!pq.empty()) {
    auto [du, u] = pq.top();
    pq.pop();
    if (du > d[u]) continue;
    for (auto [v, w] : g[u])
      if (du + w < d[v])
        pq.push({d[v] = du + w, v});
  }
  return d;
}
