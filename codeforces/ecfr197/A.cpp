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
    STR(S);
    set<string> ans;
    rep(i, sz(S) - 1) {
      if(S[i + 1] == S[i])
        ans.insert(S.substr(0, i) + S.substr(i + 2, sz(S)));
    }
    out(sz(ans));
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
