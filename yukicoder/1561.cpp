#include "templa/base.hpp"
#include "templa/common.hpp"
#include "templa/math/BerlekampMassey.hpp"
#include "templa/math/LinearRecurrence.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
#include <algorithm>
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

void __INIT__() {
  // mm::set_mod(MOD);
  // prepare_factorial();
}

#define REP rep
#define RREP rrep

bool __multi__ = false;

struct XK {

  V<ll> normarlize(V<ll> A) {
    ll N = sz(A);
    V<ll> mp(N + 2, 0);
    ll po = 0;
    each(x, A)
      if(x > 0) {
        if(!mp[x]) mp[x] = ++ po;
        x = mp[x];
      }
    return A;
  }

  V<ll> canonical(V<ll> A) {
    A = normarlize(A);
    auto B = A;
    reverse(all(B));
    B = normarlize(B);
    return min(A, B);
  }

  void solve() {
    LL(N, M);
    const V<ll> EMPTY(N, 0), DONE(N, -1);
    V<map<V<ll>, ll>> id_(N);
    V<V<V<ll>>> S(N);
    V<V<AR<ll, 2>>> nxt(N);
    queue<pll> q;

    auto get = [&](ll r, const V<ll>& A) -> int {
      auto it = id_[r].find(A);
      if(it != id_[r].end()) return it->second;
      int id = sz(S[r]);
      id_[r][A] = id;
      S[r].push(A);
      nxt[r].push(AR<ll, 2>{-1, -1});
      q.push({r, id});
      return id;
    };

    int id_empty = get(0, EMPTY);

    while(sz(q) != 0) {
      auto [r, id] = q.front();
      q.pop();
      ll nr = (r + 1 == N ? 0 : r + 1);
      V<ll> A = S[r][id];

      auto tonext = [&](V<ll> NA) -> ll {
        if(NA == EMPTY || NA == DONE) return get(nr, NA);
        return get(nr, nr == 0 ? canonical(NA) : normarlize(NA));
      };

      if(A == DONE) {
        nxt[r][id][0] = tonext(DONE);
        continue;
      }
      if(A == EMPTY) {
        nxt[r][id][0] = tonext(EMPTY);
        auto NA = A;
        NA[r] = 1;
        nxt[r][id][1] = tonext(NA);
        continue;
      }

      ll l = A[r], u = (r > 0 ? A[r - 1] : 0);

      {
        bool le = false, o = false;
        rep(i, N) {
          if(i == r) continue;
          if(A[i] > 0) o = true;
          if(l > 0 && A[i] == l) le = true;
        }
        if(l == 0 || le) {
          auto NA = A;
          NA[r] = 0;
          nxt[r][id][0] = tonext(NA);
        } else if(!o) {
          nxt[r][id][0] = tonext(DONE);
        }
      }

      {
        auto NA = A;
        if(l == 0 && u == 0)
          NA[r] = N + 1;
        else if(l > 0 && u == 0)
          NA[r] = l;
        else if(l == 0 && u > 0)
          NA[r] = u;
        else {
          NA[r] = u;
          each(x, NA)
            if(x == l) x = u;
        }
        nxt[r][id][1] = tonext(NA);
      }
    }

    ll K0 = sz(S[0]);
    V<bool> is(K0, false);
    rep(id, K0) {
      if(S[0][id] == EMPTY) continue;
      if(S[0][id] == DONE || *max_element(all(S[0][id])) == 1) {
        is[id] = true;
      }
    }

    ll L = min(M, 2LL * K0 + 5);
    V<mm> f(K0, 0);
    f[id_empty] = 1;

    V<mm> pre;
    pre.reserve(L);

    rep(c, L) {
      rep(r, N) {
        ll nr = (r + 1 == N ? 0 : r + 1);
        V<mm> nf(sz(S[nr]), 0);
        rep(id, sz(S[r])) {
          if(f[id] == 0) continue;
          ll t0 = nxt[r][id][0], t1 = nxt[r][id][1];
          if(t0 != -1) nf[t0] += f[id];
          if(t1 != -1) nf[t1] += f[id];
        }
        swap(f, nf);
      }
      mm ans = 0;
      rep(id, K0) {
        if(is[id]) ans += f[id];
      }
      pre.push(ans);
    }

    wt(xk::extrapolate_kth(pre, M - 1).val());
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
