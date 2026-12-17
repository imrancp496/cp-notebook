const int N = 5e5 + 5;
int ans = 0, B;
int freq[N], a[N], res[N];

void add(int i) {
  if (!freq[a[i]]) ans++;
  freq[a[i]]++;
}
void rmv(int i) {
  freq[a[i]]--;
  if (!freq[a[i]]) ans--;
}

void solve() {
  int n, m;
  cin >> n >> m;
  B = max(1, (int)sqrt(n));
  for (int i = 0; i < n; i++) cin >> a[i];

  // coordinate compression
  vector<int> v(a, a + n);
  sort(v.begin(), v.end());
  v.erase(unique(v.begin(), v.end()), v.end());
  for (int i = 0; i < n; i++) {
    a[i] = lower_bound(v.begin(), v.end(), a[i]) - v.begin();
  }

  vector<array<int, 4>> q(m);
  for (int i = 0; i < m; i++) {
    auto &[b, r, l, idx] = q[i];
    cin >> l >> r;
    l--, r--;
    b = l / B;
    idx = i;
  }
  sort(q.begin(), q.end());

  int s = 0, e = -1;
  for (auto [b, r, l, idx] : q) {
    while (l < s) add(--s);
    while (e < r) add(++e);
    while (s < l) rmv(s++);
    while (r < e) rmv(e--);
    res[idx] = ans;
  }
  for (int i = 0; i < m; i++) cout << res[i] << '\n';

  // reset for multiple test cases
  while (s <= e) rmv(s++);
}