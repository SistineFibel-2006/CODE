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
  INT(N);
  V<ll> f(N, LINF);
  f[0] = 0;
  rep(i, N - 1) {
    V<ll> nf(N, LINF);
    LL(L, P);
    --L;
    rep(j, N) {
      chmin(nf[j], f[j]);
      if(j >= L) chmin(nf[j + 1], f[j] + P);
    }
    swap(f, nf);
  }
  LL(L, P);
  --L;
  ll ans = LINF;
  rep(i, L, N) chmin(ans, f[i]);
  debug(f);
  wt(ans == LINF ? -1 : ans + P);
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
