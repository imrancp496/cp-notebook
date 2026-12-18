using vvi = vector<vector<int>>;
vvi rotate(vvi &a, bool clockwise = true) {
  int n = a.size(), m = a[0].size();
  vvi right(m, vector<int>(n)), left = right;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      right[j][n - 1 - i] = a[i][j];
      left[m - 1 - j][i] = a[i][j];
    }
  }
  return clockwise ? right : left;
}