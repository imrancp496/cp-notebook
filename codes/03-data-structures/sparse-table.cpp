struct SparseTable {
  vector<vector<int>> st;
  vector<int> lg;

  SparseTable(vector<int> &a) {
    int n = a.size(), k = 32 - __builtin_clz(n);
    st.assign(n, vector<int>(k));
    lg.resize(n + 1);
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    for (int i = 0; i < n; i++) st[i][0] = a[i];
    for (int j = 1; j < k; j++) {
      for (int i = 0; i + (1 << j) <= n; i++) {
        st[i][j] = min(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
      }
    }
  }

  int query(int l, int r) {
    int j = lg[r - l + 1];
    return min(st[l][j], st[r - (1 << j) + 1][j]);
  }
};