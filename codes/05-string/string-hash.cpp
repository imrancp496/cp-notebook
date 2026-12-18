const int MAX = 1e6 + 6;
const int mod[2] = {(int)1e9 + 7, (int)1e9 + 9};
const int pr[2] = {37, 41};
inline int add(int x, int y, int c) { return (x + y) % mod[c]; }
inline int sub(int x, int y, int c) { return (x - y + mod[c]) % mod[c]; }
inline int mul(int x, int y, int c) { return (1ll * x * y) % mod[c]; }
int pw[2][MAX];

void precompute() {
  for (int c = 0; c < 2; c++) {
    pw[c][0] = 1;
    for (int i = 1; i < MAX; i++)
      pw[c][i] = mul(pw[c][i - 1], pr[c], c);
  }
}

struct HashedString {
  int n;
  string s;
  vector<int> pref[2];
  HashedString() {}
  HashedString(string _s) { s = _s; init(); }
  void init() {
    pref[0].clear();
    pref[1].clear();
    n = s.size();
    s = " " + s;
    for (int c = 0; c < 2; c++) {
      pref[c].push_back(0);
      for (int i = 1; i <= n; i++)
        pref[c].push_back(
          add(mul(pref[c][i - 1], pr[c], c), s[i] - 'a' + 1, c)
        );
    }
  }
  pair<int, int> getHash(int l, int r) {
    l++; r++;
    return {
      sub(pref[0][r], mul(pref[0][l - 1], pw[0][r - l + 1], 0), 0),
      sub(pref[1][r], mul(pref[1][l - 1], pw[1][r - l + 1], 1), 1)
    };
  }
};