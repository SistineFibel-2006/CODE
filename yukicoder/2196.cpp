#ifdef MAIN 
bool __multi__ = 0;

namespace XK {

  void solve() {
  	int N; cin >> N;
  	V<int> A(N * 2), B(N * 2), X(N), Y(N);
  	rep(i, N * 2) cin >> A[i];
  	rep(i, N * 2) cin >> B[i];
  	rep(i, N) cin >> X[i]; rep(i, N) cin >> Y[i];
  	ll ans = 0;
  	rep(i, N) {
  		ll res1 = max(A[2 * i] + A[2 * i + 1], B[2 * i] + B[2 * i + 1]) + X[i];
  		ll res2 = max(A[2 * i] + B[2 * i + 1], B[2 * i] + A[2 * i + 1]) + Y[i];
  		ans += max(res1, res2);
  	}
  	cout << ans;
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