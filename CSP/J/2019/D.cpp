#ifdef MAIN 
bool __multi__ = 0;
using INT = long long;

namespace XK {

  void solve() {
  	int N, M, Q; cin >> N >> M >> Q;
  	V<V<int>> e(N);
  	V<AR<int, 2>> dep(N, {INF, INF});
  	dep[0][0] = 0;
  	rep(i, M) {
  		int u, v; cin >> u >> v; -- u, -- v;
  		e[u].pb(v);
  		e[v].pb(u);
  	}

  	queue<pair<int, int>> q;
  	q.push({0, 0});
  	while(!empty(q)) {
  		auto [u, x] = q.front(); q.pop();
  		for(auto v : e[u]) {
  			int nxt = x ^ 1;
  			if(chmin(dep[v][nxt], dep[u][x] + 1))
  				q.push({v, nxt});
  		}
  	}
		rep(i, Q) {
			int a, L; cin >> a >> L; -- a;
			if(dep[a][L % 2] <= L) cout << "Yes\n";
			else cout << "No\n";

		}

  }
};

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
#define MAIN
#include __FILE__
signed main() {ios::sync_with_stdio(0);cin.tie(0);fixed(cout).precision(12);int t = 1;if(__multi__) cin >> t;while(t --) XK::solve();}
#endif