#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <typename T>
using oset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template <typename T, typename R>
using omap = tree<T, R, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int INF = 1e9;

int main() {
  // ordered set (no duplicates)
  oset<int> st;
  st.insert(1);
  st.insert(2);
  cout << *st.find_by_order(0) << '\n'; // k-th element (0-indexed)
  cout << st.order_of_key(2) << '\n'; // number of elements < k

  // ordered multiset: store {value, unique id}
  oset<pair<int, int>> mst;
  int ct = 0;
  mst.insert({1, ct++});
  mst.insert({1, ct++});
  mst.insert({2, ct++});
  cout << mst.find_by_order(2)->first << '\n'; // k-th element
  cout << mst.order_of_key({2, -INF}) << '\n'; // number of elements < 2
  // erase one copy of x: mst.erase(mst.lower_bound({x, -INF}));

  // ordered map
  omap<int, int> mp;
  mp[1] = 10;
  mp[2] = 20;
  cout << mp.find_by_order(0)->second << '\n'; // value of k-th key
  cout << mp.order_of_key(2) << '\n'; // number of keys < k
}