int n, m; cin >> n >> m;
int a[n];
for (auto &i : a) cin >> i;
ll sum = accumulate(a, a + n, 0ll);
int mx = *max_element(a, a + n);
cout << max<ll>(mx, (sum + m - 1) / m) << '\n';