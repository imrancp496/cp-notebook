// 0/1 knapsack, O(n * W)
// unbounded: loop j upwards from w[i]
ll knapsack(vector<int>& w, vector<ll>& v,
            int W) {
  vector<ll> dp(W + 1);
  for (int i = 0; i < (int)w.size(); i++)
    for (int j = W; j >= w[i]; j--)
      dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
  return dp[W];
}
