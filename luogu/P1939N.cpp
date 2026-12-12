#include "templa/base.hpp"
// #include "templa/common.hpp"
// #include "templa/dynamic_modint.hpp"

// typedef mint mm;

#include "templa/math/ModInt.hpp"

using mm = xk::ModInt1000000007;

#include "templa/math/LinearRecurrence.hpp"

#define REP rep
#define RREP rrep

bool __multi__ = false;

namespace XK {
void INIT();

void solve() {
  LL(T);
  V<mm> A(10);
  A[0] = A[1] = A[2] = 1;
  rep(i, 3, 10)
    A[i] = A[i - 1] + A[i - 3];
  rep(T) [&]() {
    LL(X);
    wt(xk::extrapolate_kth(A.as_vector(), X - 1));
  }();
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
