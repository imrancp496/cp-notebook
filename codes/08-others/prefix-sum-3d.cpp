vector<vector<vector<ll>>> a(
  n + 1, vector<vector<ll>>(n + 1, vector<ll>(n + 1, 0)));
vector<vector<vector<ll>>> P(
  n + 1, vector<vector<ll>>(n + 1, vector<ll>(n + 1, 0)));
for (int i = 1; i <= n; i++)
  for (int j = 1; j <= n; j++)
    for (int k = 1; k <= n; k++)
      cin >> a[i][j][k];
for (int i = 1; i <= n; i++)
  for (int j = 1; j <= n; j++)
    for (int k = 1; k <= n; k++)
      P[i][j][k] =
          a[i][j][k]
        + P[i - 1][j][k]
        + P[i][j - 1][k]
        + P[i][j][k - 1]
        - P[i - 1][j - 1][k]
        - P[i - 1][j][k - 1]
        - P[i][j - 1][k - 1]
        + P[i - 1][j - 1][k - 1];
int q;
cin >> q;
while (q--) {
  int l1, r1, l2, r2, l3, r3;
  cin >> l1 >> r1 >> l2 >> r2 >> l3 >> r3;
  ll result =
      P[r1][r2][r3]
    - P[l1 - 1][r2][r3]
    - P[r1][l2 - 1][r3]
    - P[r1][r2][l3 - 1]
    + P[l1 - 1][l2 - 1][r3]
    + P[l1 - 1][r2][l3 - 1]
    + P[r1][l2 - 1][l3 - 1]
    - P[l1 - 1][l2 - 1][l3 - 1];
  cout << result << '\n';
}