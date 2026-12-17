#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using i128 = __int128;
using u128 = unsigned __int128;

random_device rd;
mt19937_64 gen(rd());

ll rand(ll lo, ll hi) {
  uniform_int_distribution<ll> dist(lo, hi);
  return dist(gen);
}

ld randld(ld lo, ld hi, ll d) {
  ll p = 1;
  for (ll i = 0; i < d; i++) p *= 10;
  return (ld)rand(llround(lo * p), llround(hi * p)) / p;
}

vector<int> perm(int n) {
  vector<int> p(n);
  iota(p.begin(), p.end(), 1);
  shuffle(p.begin(), p.end(), gen);
  return p;
}

vector<pii> tree(int n) {
  vector<int> p = perm(n);
  vector<pii> e;
  for (int i = 2; i <= n; i++) {
    e.push_back({p[rand(1, i - 1) - 1], p[i - 1]});
  }
  shuffle(e.begin(), e.end(), gen);
  return e;
}

vector<pii> graph(int n, int m, bool con, bool dir) {
  ll mx = dir ? 1ll * n * (n - 1) : 1ll * n * (n - 1) / 2;
  m = min<ll>(m, mx);                 
  if (con) m = max(m, n - 1);
  vector<pii> e; set<pii> used;
  auto add = [&](int u, int v) {
    if (u == v) return;
    pii key = dir ? make_pair(u, v) : make_pair(min(u, v), max(u, v));
    if (used.insert(key).second) e.push_back({u, v});
  };
  if (con) {
    for (auto [u, v] : tree(n)) {
      if (rand(0, 1)) swap(u, v);
      add(u, v);
    }
  }
  while (e.size() < m) {
    add(rand(1, n), rand(1, n));
  }
  shuffle(e.begin(), e.end(), gen);
  return e;
}

void solve() {
}

signed main() {
  // freopen("in.txt", "r", stdin);
  // freopen("out.txt", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  int tc = rand(1, 1);
  // cout << tc << '\n';
  while (tc--) solve();
}