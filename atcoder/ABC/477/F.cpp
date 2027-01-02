#ifdef MAIN 
bool __multi__ = 0;

namespace XK {
using ll = int64_t;
using pll = pair<ll, ll>;
const ll LINF = 0x1fffffffffffffff;


struct RangeSet{
    vector<vector<ll>> data;
    vector<ll> x;
    ll siz_x = 1;
    RangeSet(vector<pll> a){
        sort(a.begin(), a.end());
        if(a.size()) x.push_back(a[0].first);
        for(auto& i : a) if(x.back() != i.first) x.push_back(i.first);
        while(x.size() > siz_x) siz_x *= 2;
        while(x.size() < siz_x) x.push_back(LINF);
        data.resize(siz_x * 2);
        ll at = 0;
        for(auto& i : a){
            if(x[at] != i.first) at++;
            data[siz_x + at].push_back(i.second);
        }
        for(ll i = siz_x; --i; ){
            data[i].resize(data[i * 2].size() + data[i * 2 + 1].size());
            merge(data[i * 2].begin(), data[i * 2].end(), data[i * 2 + 1].begin(), data[i * 2 + 1].end(), data[i].begin());
        }
    }
    ll count(ll x1, ll x2, ll y1, ll y2) const { // [x1, x2) × [y1, y2)
        ll l = lower_bound(x.begin(), x.end(), x1) - x.begin(), r = lower_bound(x.begin(), x.end(), x2) - x.begin();
        l += siz_x; r += siz_x;
        ll ans = 0;
        for(; l < r; l /= 2, r /= 2){
            if(l & 1){
                ans += lower_bound(data[l].begin(), data[l].end(), y2) - lower_bound(data[l].begin(), data[l].end(), y1);
                l++;
            }
            if(r & 1){
                r--;
                ans += lower_bound(data[r].begin(), data[r].end(), y2) - lower_bound(data[r].begin(), data[r].end(), y1);
            }
        }
        return ans;
    }
};

  void solve() {
  	int N, M, Q;cin >> N >> M >> Q;
  	V<pair<ll, ll>> A(N);
  	rep(i, N) 
  	RangeSet st(A);
  	rep(i, Q) {
  		int x1, x2, y1, y2; cin >> x1 >> x2 >> y1 >> y2;
  		cout << st.count(x1, x2 + 1, y1, y2 + 1) << '\n';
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