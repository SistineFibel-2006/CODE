#include "templa/base.hpp"
#include "templa/common.hpp"
// #include "templa/dynamic_modint.hpp"
#include "templa/math/ModInt.hpp"

#include "templa/math/LinearRecurrence.hpp"

// typedef mint mm;
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;
#define REP rep
#define RREP rrep

bool __multi__ = false;

namespace XK {
void INIT();

void solve() {
  LL(N, M, K);
  ll S = 1 << (M - 1);
  V<V<ll>> E(S);
  rep(u, S)
    rep(bit, 2) {
      int now = (u << 1) | bit;
      if(__builtin_popcount(now) <= K)
        E[u].push(now & (S - 1));
    }

  V<mm> A(2 * S);
  A[0] = S;

  rep(s, S) {
    V<mm> f(S);
    f[s] = 1;
    rep(len, 1, 2 * S) {
      V<mm> nf(S);
      rep(u, S)
        each(v, E[u]) nf[v] += f[u];
      swap(f, nf);
      A[len] += f[s];
    }
  }

  wt(xk::extrapolate_kth(A.as_vector(), N));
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
