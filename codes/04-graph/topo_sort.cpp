// 0-indexed; size < n means there is a cycle
vector<int> topoSort(vector<vector<int>>& g) {
  int n = g.size();
  vector<int> in(n), order;
  for (auto& adj : g) for (int v : adj) in[v]++;
  for (int i = 0; i < n; i++)
    if (!in[i]) order.push_back(i);
  for (int i = 0; i < (int)order.size(); i++)
    for (int v : g[order[i]])
      if (--in[v] == 0) order.push_back(v);
  return order;
}
