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
  STR(S);
  V<ll> R(N);
  iota(all(R), 0);
  rep(i, M) {
    LL(l, r);
    --l, --r;
    chmax(R[l], r);
  }
  rep(i, 1, N) chmax(R[i], R[i - 1]);
  V<ll> pre(N, 0);
  rep(i, N) pre[i] = (S[i] == '1');
  pre = xk::cumsum(pre, 0);
  V<mm> f(N + 1, 0);
  f[0] = 1;
  rep(i, N) {
    V<mm> nf(N + 1, 0);
    int len = i + 1;
    int c1 = pre[R[i]], c0 = R[i] + 1 - c1;
    int lo = max<int>(0ll, len - c0), hi = min<int>(len, c1);
    rep(j, lo, hi + 1) {
      mm now = f[j];
      if(j > 0) now += f[j - 1];
      nf[j] = now;
    }
    swap(f, nf);
  }

  wt(f[pre.back()].val());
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
