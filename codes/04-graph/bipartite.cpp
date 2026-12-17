bool isBipartite(int n, vector<vector<int>> &adj) {
  vector<int> color(n, -1);
  for (int s = 0; s < n; s++) {  // handles disconnected graphs
    if (color[s] != -1) continue;
    color[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : adj[u]) {
        if (color[v] == -1) {
          color[v] = color[u] ^ 1;  // opposite color
          q.push(v);
        } else if (color[v] == color[u]) {
          return 0;  // same color on both ends
        }
      }
    }
  }
  return 1;
}