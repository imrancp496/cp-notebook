int n; cin >> n;
pair<int, int> p[n];
for (int i = 0; i < n; i++) {
  cin >> p[i].second >> p[i].first;
}

sort(p, p + n);
int end = -1, ct = 0;
for (int i = 0; i < n; i++) {
  if (p[i].second >= end) {
    ct++;
    end = p[i].first;
  }
}
cout << ct << '\n';