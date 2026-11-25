#include "templa/base.hpp"
#include "templa/common.hpp"
#include "templa/dynamic_modint.hpp"

#include "templa/ds/BIT.hpp"

typedef mint mm;
#define REP rep
#define RREP rrep

bool __multi__ = false;

namespace XK {
void INIT();


void solve() {
  LL(N);
  BIT bit(N);
  rep(i, N) {
    LL(X); bit.add(i, X);
  }
  wt(bit.sum(0, N - 1));


}
}

void XK::INIT() {
  mm::set_mod(MOD);
  // prepare_factorial();
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;
  XK::INIT();
  if (__multi__) cin >> t;
  while (t--) XK::solve();
}
