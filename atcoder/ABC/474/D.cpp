#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
#define sz(x) ssize(x)
#define rg register
#define rep(i, a, b) for(rg int i = (a); i < (b); i ++)
#define rrep(i, a, b) for(rg int i = (b); i --> (a); )
#define all(x) begin(x), end(x)
#define fst first
#define snd second
#define pb push_back
template<class T> using v = vector<T>;


namespace XK {

	void solve() {
		int N; cin >> N;
		v<int> A(N), B(N), W(N);
		bool flg = 0;
		rep(i, 0, N) cin >> A[i];
		rep(i, 0, N) cin >> B[i];
		rep(i, 0, N) {
			if(A[i] <= B[i]) W[i] = 1;
			else W[i] = 1e18, flg = 1;
		}
		if(flg) {
			cout << "Yes\n";
			rep(i, 0, N) cout << W[i] << " \n"[i == N - 1];
		} else cout << "No\n";
	}
};

signed main() {
	ios::sync_with_stdio(0); cin.tie(0);
	int t = 1;
	// cin >> t;
	while(t --) XK::solve();
}