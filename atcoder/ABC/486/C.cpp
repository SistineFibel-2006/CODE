#include "templa/base.hpp"
#include "templa/common.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

#define REP rep
#define RREP rrep

bool __multi__ = false;

namespace XK {
void INIT();

void solve() {
  INT(N, K);
  STR(S);
  ll ans = 0;
  rep(i, K) {
    V<int> A;
    rep(j, i, N, K) {
      if(S[j] == 'o')
        A.push(1);
      else
        A.push(0);
    }
    auto B = xk::run_length_encode(A);
    each(x, y, B)
      if(x == 1) ans ++;
    debug(B);
  }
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
