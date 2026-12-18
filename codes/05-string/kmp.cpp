vector<int> getPi(string &s) {
  int n = s.size();
  vector<int> pi(n);
  for (int i = 1; i < n; i++) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}
vector<int> kmp(string &s, string &p) {
  if (p.empty()) return {};
  vector<int> idx, pi = getPi(p);
  int n = s.size(), m = p.size(), j = 0;
  for (int i = 0; i < n; ++i) {
    while (j > 0 && s[i] != p[j]) j = pi[j - 1];
    if (s[i] == p[j]) ++j;
    if (j == m) {
      idx.push_back(i - m + 1);
      j = pi[j - 1];
    }
  }
  return idx;
}