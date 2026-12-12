#include "templa/base.hpp"
#include "templa/common.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
#include <algorithm>
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

#define REP rep
#define RREP rrep

bool __multi__ = true;

namespace XK {
void INIT();

void solve() {
  INT(N, M);
  map<ll, V<pll>> E;
  rep(M) {
    INT(u, v);
    LL(C);
    --u, --v;
    E[C].push({u, v});
  }
  V<ll> f(N);
  each(C, ed, E) {
    V<pll> now;
    each(u, v, ed) {
      now.push({v, f[u] + C});
      now.push({u, f[v] + C});
    }
    each(u, v, now) chmax(f[u], v);
  }
  ll ans = 0;
  // each(C, ed, E) debug(C);
  debug(f);
  rep(i, N) chmax(ans, f[i]);
  wt(ans);
}
} // namespace XK

void XK::INIT() {
  // mm::set_mod(MOD);
  // prepare_factorial();
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;
  XK::INIT();
  if(__multi__) cin >> t;
  while(t--) XK::solve();
}
