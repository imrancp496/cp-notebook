random_device rd;
mt19937_64 gen(rd());
ll rand(ll lo, ll hi) {
  uniform_int_distribution<ll> dist(lo, hi);
  return dist(gen);
}
