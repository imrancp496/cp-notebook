using pd = pair<double, double>;
vector<pd> p;
bool cmp(pd a, pd b) { return a.second < b.second; }
double calc(pd a, pd b) {
  double dx = a.first - b.first;
  double dy = a.second - b.second;
  return sqrt(dx * dx + dy * dy);
}
double dist(int l, int r) {
  double mn = 1e18;
  for (int i = l; i < r; i++) {
    for (int j = i + 1; j <= r; j++) {
      mn = min(mn, calc(p[i], p[j]));
    }
  }
  return mn;
}
vector<pd> strip(int l, int r, double d, pd pm) {
  vector<pd> np;
  for (int i = l; i <= r; i++) {
    if (fabs(p[i].first - pm.first) < d) np.push_back(p[i]);
  }
  return np;
}
double minDis(vector<pd> np) {
  sort(all(np), cmp);
  double mn = 1e18;
  int sz = np.size();
  for (int i = 0; i < sz; i++) {
    for (int j = i + 1; j < sz and
         np[j].second - np[i].second < mn; j++) {
      mn = min(mn, calc(np[i], np[j]));
    }
  }
  return mn;
}
double closestPair(int l, int r) {
  if (r - l <= 2) return dist(l, r);
  int mid = (l + r) / 2;
  pd pm = p[mid];
  double d = min(closestPair(l, mid),
                 closestPair(mid + 1, r));
  return min(d, minDis(strip(l, r, d, pm)));
}