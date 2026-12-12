#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <assert.h>

using namespace std;

using ll = long long;
#define rep(i, N) for(int i = 0; i < (N); i ++)
const ll INF = 1LL << 60;

void solve() {
	ll N; cin >> N;
	vector<vector<int>> E(N);
	rep(i, N - 1) {
		ll u, v; cin >> u >> v; -- u, -- v;
		E[u].push_back(v), E[v].push_back(u);
	}
	vector<int> order = {0};
	vector<int> fa(N, -2); fa[0] = -1;
	rep(i, order.size()) {
		int u = order[i];
		for(auto v : E[u]) if(fa[v] == -2) {
			fa[v] = u;
			order.push_back(v);
		}
	}
	vector<int> dis(N, 0);
	vector<ll> dp(N, 0);
	for(auto u : order) {
		for(auto son : E[u]) if(son != fa[u]) {
			assert(dis[son] == 0);
			dis[son] = dis[u] + 1;
			dp[0] += dis[son];
		}
	}

	vector<ll> sz(N, 1);
	for(int i = N; i -- > 1; ) {
		int u = order[i];
		sz[fa[u]] += sz[u];
	}

	for(auto u : order) for(auto son : E[u]) if(son != fa[u]) {
		dp[son] = dp[u] + N - 2 * sz[son];
	}

	rep(i, N) cout << dp[i] << " \n"[i == N - 1];
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);
	int t = 1;
	// cin >> t;
	while(t --) solve(); 
}