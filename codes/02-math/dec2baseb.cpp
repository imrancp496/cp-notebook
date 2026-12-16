vector<int> dec2baseb(ll n, ll b) {
  vector<int> pows;
  if (n == 0) pows.push_back(0);
  while (n > 0) {
    pows.push_back(n % b);
    n /= b;
  }
  return pows; // lsd in pows[0]
}