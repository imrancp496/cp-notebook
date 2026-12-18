vector<int> lis(vector<int> &a) {
  int n = a.size(); vector<int> t, idx, par(n, -1), res;
  for (int i = 0; i < n; i++) {
    int p = lower_bound(t.begin(), t.end(), a[i]) - t.begin();
    if (p == (int)t.size()) t.push_back(a[i]), idx.push_back(i);
    else t[p] = a[i], idx[p] = i;
    if (p) par[i] = idx[p - 1];
  }
  for (int i = idx.empty() ? -1 : idx.back(); i != -1; i = par[i]) res.push_back(a[i]);
  reverse(res.begin(), res.end()); return res;
}

vector<int> lis2(vector<int> &a) {
  int n = a.size(), b = 0; vector<int> dp(n, 1), par(n, -1), res;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < i; j++)
      if (a[j] < a[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1, par[i] = j;
    if (dp[i] > dp[b]) b = i;
  }
  for (int i = n ? b : -1; i != -1; i = par[i]) res.push_back(a[i]);
  reverse(res.begin(), res.end()); return res;
}