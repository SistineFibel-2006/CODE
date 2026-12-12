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
    bool ans = 1;
    AR<string, 2> T;
    rd(T);
    STR(S);
    debug(S, T);
    rep(i, 2) {
      bool ok = 0;
      each(x, T[i]) {
        debug(x, S[i]);
        if(x == S[i]) ok = 1;
      }
      debug(ok);
      ans &= ok;
    }
    wt(ans ? "Yes" : "No");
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
