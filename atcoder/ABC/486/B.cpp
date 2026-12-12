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
  INT(N, M);
  VEC(int, A, N);
  multiset<int> st;
  rep(i, N) st.insert(A[i]);
  rep(i, M) {
    INT(X, Y);
    multiset<int> nst;
    each(c, st) {
      if(c == X)
        nst.insert(Y);
      else
        nst.insert(c);
    }
    swap(st, nst);
  }
  each(c, st) wt(c);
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
