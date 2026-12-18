template<class T, class = void>
struct is_it : false_type {};
template<class T>
struct is_it<T, void_t<typename T::iterator>>
  : true_type {};

template<class A, class B>
void pr(const pair<A, B>& p);
template<class T> void pr(const T& x) {
  if constexpr (is_it<T>::value &&
                !is_convertible_v<T, string>) {
    cerr << "{";
    bool first = true;
    for (const auto& e : x) {
      if (!first) cerr << ", ";
      first = false;
      pr(e);
    }
    cerr << "}";
  } else cerr << x;
}
template<class A, class B>
void pr(const pair<A, B>& p) {
  cerr << "("; pr(p.first);
  cerr << ", "; pr(p.second); cerr << ")";
}
template<class... T>
void dbg_out(const T&... x) {
  ((cerr << " ", pr(x)), ...);
  cerr << endl;
}
#define dbg(...) cerr << __LINE__ << " [" << #__VA_ARGS__ << "]:", dbg_out(__VA_ARGS__)

void tham() {
  cerr << "-- paused, press Enter --" << endl;
#ifdef _WIN32
  ifstream key("CON");
#else
  ifstream key("/dev/tty");
#endif
  key.get();
}