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
    STR(S);
    ll s = 0;
    each(x, S)
      if(x == '1') s ++;
    ll now = 0;
    rep(i, s)
      if(S[i] == '1') now ++;
    int mxx = now;
    rep(i, s, N) {
      if(S[i] == '1') now ++;
      if(S[i - s] == '1') now--;
      chmax(mxx, now);
    }
    wt(s - mxx);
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
