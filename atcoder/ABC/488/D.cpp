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
    LL(N);
    V<ll> P(N);
    rep(i, N) {
      rd(P[i]);
      --P[i];
    }
    V<ll> mul(N);
    rep(20) {
      rep(i, N) mul[i] = P[P[i]];
      swap(mul, P);
    }
    V<ll> cnt(N, 0);
    rep(i, N) cnt[P[i]] ++;
    ll ans = 0;
    rep(i, N) ans += cnt[i] * (cnt[i] - 1) / 2;
    wt(ans);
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
