#include "templa/base.hpp"
#include "templa/common.hpp"
#include "templa/dynamic_modint.hpp"

typedef mint mm;
#define REP rep
#define RREP rrep

bool __multi__ = false;

namespace XK {
void INIT();

void solve() {
  ll ans = 0;
  LL(K);
  rep(i, 1, K + 1) {
    for(int j = 1; j * i <= K; j++)
      for(ll k = 1; i * j * k <= K; k++)
        ans++;
  }
  wt(ans);
}
} // namespace XK

void XK::INIT() {
  mm::set_mod(MOD);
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
