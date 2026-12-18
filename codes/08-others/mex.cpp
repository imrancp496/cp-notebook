int mex(vector<int> &a) {
  int n = a.size();
  vector<bool> b(n + 1);
  for (int x : a)
    if (0 <= x && x <= n) b[x] = 1;
  for (int i = 0; i <= n; i++) {
    if (!b[i]) return i;
  }
  return n + 1;
}