vector<ll> ys, len;
vector<int> cnt;
void upd(int p, int s, int e, int l, int r, int v) {
  if (r < s or e < l) return;
  if (l <= s and e <= r) cnt[p] += v;
  else {
    int m = (s + e) / 2;
    upd(2 * p, s, m, l, r, v);
    upd(2 * p + 1, m + 1, e, l, r, v);
  }
  if (cnt[p]) len[p] = ys[e + 1] - ys[s];
  else len[p] = s == e ? 0 : len[2 * p] + len[2 * p + 1];
}
ll unionArea(vector<array<ll, 4>> &rects) {
  vector<array<ll, 4>> ev;
  ys.clear();
  for (auto [x1, y1, x2, y2] : rects) {
    ev.push_back({x1, 1, y1, y2});
    ev.push_back({x2, -1, y1, y2});
    ys.push_back(y1), ys.push_back(y2);
  }
  sort(all(ys));
  ys.erase(unique(all(ys)), ys.end());
  int k = (int)ys.size() - 1;
  if (k <= 0) return 0;
  cnt.assign(4 * k, 0), len.assign(4 * k, 0);
  sort(all(ev));
  auto id = [&](ll y) {
    return lower_bound(all(ys), y) - ys.begin();
  };
  ll ans = 0;
  for (int i = 0; i < (int)ev.size(); i++) {
    if (i) ans += len[1] * (ev[i][0] - ev[i - 1][0]);
    int l = id(ev[i][2]), r = id(ev[i][3]) - 1;
    if (l <= r) upd(1, 0, k - 1, l, r, ev[i][1]);
  }
  return ans;
}