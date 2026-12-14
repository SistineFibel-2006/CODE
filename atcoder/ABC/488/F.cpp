#include "templa/base.hpp"
#include "templa/common.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
// using mm = xk::ModInt1000000007;
using mm = xk::ModInt998244353;

void __INIT__() {
  // mm::set_mod(MOD);
  // prepare_factorial();
}

#define REP rep
#define RREP rrep

bool __multi__ = false;

struct XK {
  V<mm> inv2;
  void solve() {
    LL(N);
    ll M = 2 * N;
    V<ll> deg(M + 1, 0);
    V<bool> one(M + 1, false);
    V<pii> ed;
    rep(i, N) {
      LL(a, b);
      if(a == b)
        one[a] = true;
      else {
        if(a > b) swap(a, b);
        deg[a] ++;
        deg[b] ++;
        ed.push({a, b});
      }
    }
    V<mm> q(M + 1, 0), p(M + 1, 0);
    mm sump = 0, sumv = 0;
    rep(u, 1, M + 1) {
      q[u] = one[u] ? 0 : inv2[deg[u]];
      p[u] = (1 - q[u]);
      sump += p[u];
      sumv += p[u] * q[u];
    }
    sort(all(ed));
    ed.erase(unique(all(ed)), ed.end());
    mm ans = sump * sump + sumv;
    each(u, v, ed) {
      ans -= (mm)2 * q[u] * q[v];
    }
    wt(ans.val());
  }

  void __init__() {
    mm INV2 = (MODD + 1) / 2;
    inv2.resize(200010, 1);
    rep(i, 200000)
      inv2[i + 1] = inv2[i] * INV2;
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
