// unreachable nodes stay INT_MAX
vector<int> bfs01(int src, int n, vector<vector<pair<int, int>>> &adj) {
  vector<int> dist(n, INT_MAX);
  deque<int> dq;
  dist[src] = 0;
  dq.push_front(src);
  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    // w is 0 or 1
    for (auto [v, w] : adj[u]) {
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        if (w == 0) dq.push_front(v);
        else dq.push_back(v);
      }
    }
  }
  return dist;
}