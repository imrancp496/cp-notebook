// always type this part
struct big {
  vector<int> d; // digits, lowest first
  big(ll x = 0) : big(to_string(x)) {}
  big(const string &s) : d(s.rbegin(), s.rend()) {
    for (int &x : d) x -= '0';
    fix();
  }
  big &fix() { // carry, remove leading zeros
    int c = 0;
    for (int &x : d) {
      x += c;
      c = x < 0 ? -1 : x / 10;
      x -= c * 10;
    }
    for (; c > 0; c /= 10) d.push_back(c % 10);
    while (d.size() > 1 and !d.back()) d.pop_back();
    return *this;
  }
  int size() const { return d.size(); }
};
using cb = const big &;

bool operator<(cb a, cb b) {
  if (a.size() == b.size()) {
    for (int i = a.size() - 1; i >= 0; i--) {
      if (a.d[i] != b.d[i]) return a.d[i] < b.d[i];
    }
  }
  return a.size() < b.size();
}
bool operator>(cb a, cb b) { return b < a; }
bool operator<=(cb a, cb b) { return !(b < a); }
bool operator>=(cb a, cb b) { return !(a < b); }
bool operator==(cb a, cb b) { return a.d == b.d; }
bool operator!=(cb a, cb b) { return a.d != b.d; }

big operator+(big a, cb b) {
  a.d.resize(max(a.size(), b.size()));
  for (int i = 0; i < b.size(); i++) a.d[i] += b.d[i];
  return a.fix();
}
big operator-(big a, cb b) { // a >= b
  for (int i = 0; i < b.size(); i++) a.d[i] -= b.d[i];
  return a.fix();
}
big operator*(cb a, cb b) {
  big c; c.d.resize(a.size() + b.size());
  for (int i = 0; i < a.size(); i++) {
    for (int j = 0; j < b.size(); j++) {
      c.d[i + j] += a.d[i] * b.d[j];
    }
  }
  return c.fix();
}

// needs: <, >=, -
pair<big, big> divmod(cb a, cb b) {
  big q, r; q.d.resize(a.size());
  for (int i = a.size() - 1; i >= 0; i--) {
    r.d.insert(r.d.begin(), a.d[i]);
    r.fix();
    while (r >= b) r = r - b, q.d[i]++;
  }
  return {q.fix(), r};
}
big operator/(cb a, cb b) { return divmod(a, b).first; }
big operator%(cb a, cb b) { return divmod(a, b).second; }

ostream &operator<<(ostream &out, cb a) {
  for (int i = a.size() - 1; i >= 0; i--) out << a.d[i];
  return out;
}