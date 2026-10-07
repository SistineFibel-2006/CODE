#ifdef MAIN 
bool __multi__ = 0;

namespace XK {

template <class S, S op(S, S)>
struct Segtree {
  int n, s;
  S e;
  vector<S> d;
  Segtree() = default;
  Segtree(unsigned n, S e) : n(n), s(bit_ceil(n)), e(e) {
    d.assign(2 * s, e);
  }
  Segtree(const vector<S>& v, S e) : Segtree(v.size(), e) {
    ranges::copy(v, d.begin() + s);
    for (int i = s - 1; i >= 1; i--)
      d[i] = op(d[2 * i], d[2 * i + 1]);
  }
  void set(int p, S x) {
    d[p += s] = x;
    while ((p >>= 1) >= 1)
      d[p] = op(d[2 * p], d[2 * p + 1]);
  }
  S get(int p) {
    return d[p + s];
  }
  S prod(int l, int r) {
    S sml = e, smr = e;
    l += s, r += s;
    while (l < r) {
      if (l & 1) sml = op(sml, d[l++]);
      if (r & 1) smr = op(d[--r], smr);
      l >>= 1, r >>= 1;
    }
    return op(sml, smr);
  }
  template <class G>
  int max_right(int l, G f) {
    if (l == n) return n;
    l += s;
    S sm = e;
    while (1) {
      while (l % 2 == 0) l >>= 1;
      S t = op(sm, d[l]);
      if (!f(t)) break;
      sm = t;
      if (l++, (l & -l) == l) return n;
    }
    while (l < s) {
      l = 2 * l;
      if (S t = op(sm, d[l]); f(t)) sm = t, l++;
    }
    return l - s;
  }
  template <class F>
  int min_left(int r, F f) {
    if (r == 0) return 0;
    r += s;
    S sm = e;
    while (1) {
      r--;
      while (r > 1 && (r % 2)) r >>= 1;
      S t = op(d[r], sm);
      if (!f(t)) break;
      sm = t;
      if ((r & -r) == r) return 0;
    }
    while (r < s) {
      r = 2 * r + 1;
      if (S t = op(d[r], sm); f(t)) sm = t, r--;
    }
    return r + 1 - s;
  }
};

using pii = pair<int, int>;
pii F(pii l, pii r){
  return {
    min(l.fst, r.fst + l.snd),
    r.snd + l.snd
  };
}
	void solve() {
		int N; in(N);
		string S; in(S);
		Segtree<pii, F> segt(N + 10, {LINF, 0}); 
    pii a = {0, 1}, b = {-1, -1};
		rep(i, 0, sz(S)) {
      segt.set(i, (S[i] == 'A' ? a : b));
		} // AABBAABABB 1 2 1 0 1 2 1 2 1 0
    int Q; in(Q);
		rep(_, 0, Q) {
			int op; in(op);
			if(op == 1) {
				int x; char c; in(x, c); -- x;
        segt.set(x, (c == 'A' ? a : b));
			} else {
				int l, r; in(l, r); -- l, -- r;
				if(segt.prod(l, r + 1).fst >= 0) out("Yes");
        else out("No");
			}
		}
	}
};

// [l, r] 区间内的所有前缀都 >= 0，等价于
// min_{c \in [l, r]} \sum_{i = l} ^ c A_i >= 0 

signed main() {ios::sync_with_stdio(0);cin.tie(0);fixed(cout).precision(12);int t = 1;if(__multi__) cin >> t;while(t --) XK::solve();}
#else
#include "cassert"
#include "cmath"
#include "cstdint"
#include "cstdio"
#include "cstdlib"
#include "cstring"
#include "algorithm"
#include "bitset"
#include "chrono"
#include "complex"
#include "deque"
#include "functional"
#include "iostream"
#include "limits"
#include "map"
#include "numeric"
#include "queue"
#include "random"
#include "set"
#include "sstream"
#include "string"
#include "unordered_map"
#include "unordered_set"
#include "utility"
#include "vector"
#include "array"
using namespace std;
#define int long long
using ll = long long;
using ull = unsigned long long;
const ll LINF = 0x1fffffffffffffff;
const ll MINF = 0x7fffffffffff;
#define sz(x) (int)size(x)
#define rg register
#define rep(i, a, b) for(rg int i = (a); i < (b); i ++)
#define rrep(i, a, b) for(rg int i = (b); i --> (a); )
#define all(x) begin(x), end(x)
#define fst first
#define snd second
#define pb push_back
template<class T> using v = vector<T>;
template<class T, std::size_t N> using ar = array<T, N>;
namespace IO {
	template<class... Ts> void in(Ts&... t);
  [[maybe_unused]] void print(){}
  template<class T, class... Ts> void print(const T& t, const Ts&... ts);
  template<class... Ts> void out(const Ts&... ts){ print(ts...); cout << '\n'; }
  namespace IO{
      #define VOID(a) decltype(void(a))
      struct S{ S(){ cin.tie(nullptr)->sync_with_stdio(0); fixed(cout).precision(12); } }S;
      template<int I> struct P : P<I-1>{};
      template<> struct P<0>{};
      template<class T> void i(T& t){ i(t, P<3>{}); }
      void i(vector<bool>::reference t, P<3>){ int a; i(a); t = a; }
      template<class T> auto i(T& t, P<2>) -> VOID(cin >> t){ cin >> t; }
      template<class T> auto i(T& t, P<1>) -> VOID(begin(t)){ for(auto&& x : t) i(x); }
      template<class T, size_t... idx> void ituple(T& t, index_sequence<idx...>){ in(get<idx>(t)...); }
      template<class T> auto i(T& t, P<0>) -> VOID(tuple_size<T>{}){ ituple(t, make_index_sequence<tuple_size<T>::value>{}); }
      template<class T> void o(const T& t){ o(t, P<4>{}); }
      template<size_t N> void o(const char (&t)[N], P<4>){ cout << t; }
      template<class T, size_t N> void o(const T (&t)[N], P<3>){ o(t[0]); for(size_t i = 1; i < N; i++){ o(' '); o(t[i]); } }
      template<class T> auto o(const T& t, P<2>) -> VOID(cout << t){ cout << t; }
      template<class T> auto o(const T& t, P<1>) -> VOID(begin(t)){ bool first = 1; for(auto&& x : t) { if(first) first = 0; else o(' '); o(x); } }
      template<class T, size_t... idx> void otuple(const T& t, index_sequence<idx...>){ print(get<idx>(t)...); }
      template<class T> auto o(T& t, P<0>) -> VOID(tuple_size<T>{}){ otuple(t, make_index_sequence<tuple_size<T>::value>{}); }
      #undef VOID
  }
  template<class... Ts> void in(Ts&... t){ (IO::i(t), ...); }
  template<class T, class... Ts> void print(const T& t, const Ts&... ts){ IO::o(t); (IO::o((cout << ' ', ts)), ...); }
  #undef unpack
  constexpr ll debug_const(ll judge, ll debug) {
  #ifdef DEBUG
      return debug;
  #else
      return judge;
  #endif
  }
  #ifdef DEBUG
  ll __lg(ull x){ return 63 - __builtin_clzll(x); }
  #define debug(...) { print(#__VA_ARGS__); print(":"); out(__VA_ARGS__); }
  #else
  #define debug(...) void(0)
  #endif
  #define dbg debug
} using namespace IO;
#define MAIN
#include __FILE__
#endif