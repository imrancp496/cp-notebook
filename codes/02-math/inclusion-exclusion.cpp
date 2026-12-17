ll l, r;
vector<ll> p = {2, 3, 5, 7};

// count of multiples of x in [l, r]
ll cnt(ll x) {
  return r / x - (l - 1) / x;
}

void solve() {
  cin >> l >> r;
  ll k = p.size();
  ll ans = r - l + 1;
  for (ll mask = 1; mask < (1ll << k); mask++) {
    ll prod = 1;
    for (ll j = 0; j < k; j++) {
      if (mask & (1ll << j)) prod *= p[j];
    }
    ll bits = __builtin_popcountll(mask);
    if (bits % 2 == 1) {
      ans -= cnt(prod);
    } else {
      ans += cnt(prod);
    }
  }
  cout << ans << '\n';
}