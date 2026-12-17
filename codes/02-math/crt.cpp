pair<ll, ll> crtMerge(ll r1, ll m1, ll r2, ll m2) {
  ll x, y;
  ll g = xgcd(m1, m2, x, y);
  if ((r2 - r1) % g != 0) return {-1, -1};
  ll lcmm = m1 / g * m2;
  ll diff = (r2 - r1) / g;
  ll k = (i128)x * diff % (m2 / g);
  ll r = (r1 + (i128)m1 * k) % lcmm;
  if (r < 0) r += lcmm;
  return {r, lcmm};
}

ll crtGeneral(vector<ll> &r, vector<ll> &m) {
  ll R = r[0], M = m[0];
  for (int i = 1; i < (int)r.size(); i++) {
    auto [nr, nm] = crtMerge(R, M, r[i], m[i]);
    if (nr == -1) return -1;
    R = nr; M = nm;
  }
  return R;
}