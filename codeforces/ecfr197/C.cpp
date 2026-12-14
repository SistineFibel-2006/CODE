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

bool __multi__ = true;

struct XK {
  void solve() {
    LL(N);
    V<ll> A(N), val;
    rep(i, N) {
      rd(A[i]);
      --A[i];
      val.push(A[i]);
    }
    xk::sort_unique(val.as_vector());
    ll M = sz(val);
    V<ll> l1(M, -1), l2(M, -1);
    ll ans = 0, L = 1;
    rep(j, N) {
      ll x = xk::LB(val, A[j]);
      if(j) {
        if(l1[x] >= 0 && l1[x] >= L - 1) ++ ans;
        if(l2[x] >= 0 && l2[x] >= L - 1) ++ ans;
      }
      debug(L);
      chmax(L, l1[x] + 1);
      l2[x] = l1[x];
      l1[x] = j;
    }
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
