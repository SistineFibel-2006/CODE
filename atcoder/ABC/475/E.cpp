#ifdef MAIN 
bool __multi__ = 0;

namespace XK {

	const int MAXN = 30005, MAXK = 205;
	int Trie[2 * MAXN * MAXK][2];
	int siz[2 * MAXN * MAXK];
	int cntnode = 1;
	int ans[MAXN][MAXK];

	void remove(int i, int K) {
		int u = 1; siz[u] --;
		rep(k, K) u = Trie[u][ans[i][k]], siz[u] --;
	}

	void insert(int i, int K) {
		int u = 1; siz[u] ++;
		rep(k, K) {
			if(!Trie[u][ans[i][k]]) Trie[u][ans[i][k]] = ++ cntnode;
			u = Trie[u][ans[i][k]];
			siz[u] ++;
		}
	}

  void solve() {
  	int N, M, K; in(N, M, K);
  	string T; in(T);
  	V<string> S(N);
  	rep(i, N) {
  		in(S[i]);
  		rep(j, K) ans[i][j] = (S[i][j] == T[j] ? 1 : 0);
  		insert(i, K);
  	}
  	int Q; in(Q);

		V<int> path(K);
  	rep(_, Q) {
  		int p, qid; in(p, qid); -- qid, -- p;

  		remove(p, K);
  		ans[p][qid] ^= 1;
  		insert(p, K);

  		int A = 0, u = 1;
  		rep(k, K) {
  			int now = 0;
  			if(Trie[u][1]) now = siz[Trie[u][1]];

  			if(A + now <= M) {
  				A += now;
  				path[k] = 0;
  				u = Trie[u][0];
  			} else {
  				u = Trie[u][1];
  				path[k] = 1;
  			}
  		}
  		dbg(path);
  		bool ok = 0;
  		rep(k, K) {
  			int c = ans[p][k];
  			if(path[k] == 0) {
  				if(c == 1) {
  					ok = 1;
  					break;
  				}
  			} else {
  				if(c == 0) {
  					ok = 0;
  					break;
  				}
  			}
  		}

  		if(ok) out("Yes"); else out("No");



  	}

  }
};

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
const ll INF = 1ll << 60;
const ll LINF = 0x1fffffffffffffff;
const ll MINF = 0x7fffffffffff;
template <class A, class B> bool chmax(A& l, const B& r){ return r > l ? l = r, 1 : 0; }
template <class A, class B> bool chmin(A& l, const B& r){ return r < l ? l = r, 1 : 0; }
#define sz(x) ssize(x)
#define rep(i, a) for(ll i = 0; i < (a); i ++)
#define Rep(i, a, b) for(ll i = (a); i < (b); i ++)
#define rrep(i, a, b) for(ll i = (b); i --> (a); )
#define all(x) begin(x), end(x)
#define fst first
#define snd second
#define pb push_back
template<class T> using V = vector<T>;
template<class T, std::size_t N> using AR = array<T, N>;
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