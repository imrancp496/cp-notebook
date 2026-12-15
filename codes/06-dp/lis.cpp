// O(n log n), strictly increasing
// non-decreasing: use upper_bound
int lis(const vector<ll>& a) {
  vector<ll> d;
  for (ll x : a) {
    auto it = lower_bound(all(d), x);
    if (it == d.end()) d.push_back(x);
    else *it = x;
  }
  return d.size();
}
