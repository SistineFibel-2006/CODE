#include "templa/base.hpp"
#include "templa/common.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

void __INIT__() {
  // mm::set_mod(MOD);
  // prepare_factorial();
}

#define REP rep
#define RREP rrep

bool __multi__ = false;

struct XK {
  void solve() {
    LL(N, M, K);
    V<V<ll>> E(N);
    rep(M) {
      LL(u, v);
      --u, --v;
      E[u].push(v);
      E[v].push(u);
    }
    map<AR<ll, 3>, int> del;
    rep(K) {
      LL(u, v, c);
      --u, --v, --c;
      del[{u, v, c}] = 1;
    }

    V<tuple<ll, ll, ll, int>> bfs;
    V<V<char>> vis(N, V<char>(N, 0));
    bfs.push({-1, 0, 0, -1});

    for(int i = 0; i < (int)bfs.size(); ++ i) {
      auto [p, u, len, fa] = bfs[i];
      each(v, E[u]) {
        if(vis[u][v]) continue;
        if(!del.count({p, u, v})) {
          vis[u][v] = 1;
          bfs.push({u, v, len + 1, i});
          if(v == N - 1) {
            V<ll> path;
            for(int cur = (int)bfs.size() - 1; cur != -1; cur = get<3>(bfs[cur])) {
              path.push(get<1>(bfs[cur]) + 1);
            }
            reverse(all(path));
            wt(len + 1);
            wt(path);
            return;
          }
        }
      }
    }
    wt(-1);
  }

  void __init__() {
  }

  XK() {
    __init__();
    solve();
  }
};

signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  __INIT__();
  int t = 1;
  if(__multi__) cin >> t;
  while(t--) XK();
}
