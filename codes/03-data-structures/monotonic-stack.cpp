vector<int> lleq(vector<int> &a) {
  int n = a.size();
  stack<int> stk;
  vector<int> idx(n);
  for (int i = 0; i < n; i++) {
    while (!stk.empty() and a[stk.top()] > a[i]) stk.pop();
    idx[i] = stk.empty() ? -1 : stk.top();
    stk.push(i);
  }
  return idx;
}