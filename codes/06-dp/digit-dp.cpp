string num;
int d, k;
ll dp[20][20][2][2];

ll f(int pos, int cnt, bool flg, bool st) {
  if (cnt > k) return 0;
  if (pos == (int)num.size()) return cnt + (!st and d == 0) == k;
  ll &res = dp[pos][cnt][flg][st];
  if (~res) return res;
  res = 0;
  int lim = flg ? 9 : num[pos] - '0';
  for (int i = 0; i <= lim; i++) {
    bool ns = st or i;
    res += f(pos + 1, cnt + (ns and i == d), flg or i < lim, ns);
  }
  return res;
}

ll solve(ll x) {
  if (x < 0) return 0;
  num = to_string(x);
  memset(dp, -1, sizeof dp);
  return f(0, 0, 0, 0);
}