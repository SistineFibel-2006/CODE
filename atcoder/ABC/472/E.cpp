#ifdef MAIN 
bool __multi__ = 1;

namespace XK {

	struct UnionFind{
    vector<ll> data;
    UnionFind(ll n): data(n, -1){}
    bool unite(ll a, ll b){
        a = root(a); b = root(b);
        if(a == b) return 0;
        if(data[a] > data[b]) swap(a, b);
        data[a] += data[b];
        data[b] = a;
        return 1;
    }
    bool find(ll a, ll b){ return root(a) == root(b); }
    ll root(ll a){ return data[a] < 0 ? a : data[a] = root(data[a]); }
    ll size(ll a){ return -data[root(a)]; }
    ll operator[](ll a){ return root(a); }
	};


	void solve() {
		int N, M; in(N, M);
		V<pair<int,int>> W;
		V<V<int>> tree(N);
		V<int> col(N, -1);
		UnionFind uf(N);
		rep(i, M) {
			int u, v; in(u, v); -- u, -- v;
			if(uf.unite(u, v)) {
				tree[u].pb(v), tree[v].pb(u);
			} else W.pb({u, v});
		}
		auto dfs = [&](auto&&dfs, int u, int fa, int co) -> void {
			col[u] = co;
			for(auto v : tree[u]) if(v != fa) {
				dfs(dfs, v, u, 1 - co);
			}
		};
		dfs(dfs, 0, -1, 0);
		dbg(col);

		V<int> ans;

		auto dfs1 = [&](auto&&dfs1, int u, int fa, int to) -> bool {
			if(u == to) return ans.pb(u + 1), 1;
			for(auto v : tree[u]) if(v != fa) {
				if(dfs1(dfs1, v, u, to)) return ans.pb(u + 1), 1;
			}
			return 0;
		};

		for(auto [u, v] : W) {
			if(col[u] == col[v]) {
				dfs1(dfs1, u, -1, v);
				out(sz(ans)); out(ans);
				return;
			}
		}
		out(-1);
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
const ll LINF = 0x1fffffffffffffff;
const ll MINF = 0x7fffffffffff;
#define sz(x) ((int)size(x))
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