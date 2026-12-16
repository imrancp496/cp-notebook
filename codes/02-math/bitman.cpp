// iterate over set bits
for (ll t = m; t; t &= t - 1ll) {
  ll i = __builtin_ctzll(t);
}

// iterate over all mask and all its submasks, O(3^n)
for (ll m = 0; m < (1ll << n); m++) {
  // submask hi->lo
  for (ll s = m;; s = (s - 1ll) & m) {
    // use s
    if (!s) break;
  }
  // submask lo->hi
  for (ll s = 0;; s = (s - m) & m) {
    // use s
    if (s == m) break;
  }
}

// count of x in [1, n] with kth bit set
ll cnt = (n >> (k + 1)) << k;
if (n & (1ll << k)) {
  cnt += (n & ((1ll << k) - 1)) + 1;
}
