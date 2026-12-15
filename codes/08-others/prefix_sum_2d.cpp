struct Prefix2D { // query: 1-indexed, inclusive
  vector<vector<ll>> s;
  Prefix2D(const vector<vector<int>>& a) {
    int n = a.size(), m = a[0].size();
    s.assign(n + 1, vector<ll>(m + 1));
    for (int i = 1; i <= n; i++)
      for (int j = 1; j <= m; j++)
        s[i][j] = a[i-1][j-1] + s[i-1][j]
                + s[i][j-1] - s[i-1][j-1];
  }
  ll sum(int x1, int y1, int x2, int y2) {
    return s[x2][y2] - s[x1-1][y2]
         - s[x2][y1-1] + s[x1-1][y1-1];
  }
};
