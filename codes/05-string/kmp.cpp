// p[i] = longest proper border of s[0..i]
vector<int> prefixFunction(const string& s) {
  int n = s.size();
  vector<int> p(n);
  for (int i = 1, j = 0; i < n; i++) {
    while (j && s[i] != s[j]) j = p[j - 1];
    p[i] = j += s[i] == s[j];
  }
  return p;
}
// 0-indexed start positions of pat in t
vector<int> kmp(string& t, string& pat) {
  vector<int> p = prefixFunction(pat), res;
  int n = t.size(), m = pat.size();
  for (int i = 0, j = 0; i < n; i++) {
    while (j && (j == m || t[i] != pat[j]))
      j = p[j - 1];
    j += t[i] == pat[j];
    if (j == m) res.push_back(i - m + 1);
  }
  return res;
}
