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

#include "templa/ds/BIT.hpp"

struct XK {
  void solve() {
    LL(N, K);
    VEC(ll, A, N);
    ll lo = INF, hi = 1;
    rep(i, N) {
      chmin(lo, A[i]);
      chmax(hi, A[i]);
    }
    V<ll> S(N + 1);
    auto check = [&](ll M) -> ll {
      S[0] = 0;
      rep(i, N) S[i + 1] = S[i] + (A[i] - M);
      return inversion_number(S.as_vector());
    };
    ll ans = xk::binary_search([&](int M) {
      return check(M) < K;
    },
                               lo, hi + 1);
    wt(ans);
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
