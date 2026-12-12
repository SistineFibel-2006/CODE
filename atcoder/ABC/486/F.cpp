#include "templa/base.hpp"
#include "templa/common.hpp"

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

#include "templa/math/ModInt.hpp"
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

#define REP rep
#define RREP rrep

bool __multi__ = true;

namespace XK {
void INIT();

void solve() {
  LL(N, m);
  VEC(pll, R, N);
  sort(all(R));
  i128 M = m;

  V<pair<i128, i128>> pts;
  each(a, b, R) {
    if(!pts.empty() && pts.back().fst == a)
      pts.back().snd += b;
    else
      pts.push({a, b});
  }
  ll K = sz(pts);
  const i128 INF = (i128)1 << 120;
  pts.push({INF, 0});

  struct CR {
    i128 l, r;
  };

  V<pair<i128, i128>> stk;
  V<CR> ranges;

  rep(i, K) {
    i128 pos = pts[i].fst;
    i128 cnt = pts[i].snd;
    if(cnt > 1) stk.push({pos, cnt - 1});

    i128 now = pos + 1;
    i128 npos = pts[i + 1].fst;
    while(!empty(stk) && now < npos) {
      auto& [bpos, rem] = stk.back();
      i128 take = min(rem, npos - now);
      ranges.push({now - bpos, now - bpos + take - 1});
      now += take;
      rem -= take;
      if(rem == 0) stk.pop();
    }
  }

  auto ck = [&](i128 D) -> pair<i128, i128> {
    i128 totcnt = 0, totcst = 0;
    each(l, r, ranges) {
      if(l > D) continue;
      i128 right = min(r, D), c = right - l + 1;
      totcnt += c;
      totcst += (l + right) * c / 2;
      if(totcst > M) return {totcnt, M + 1};
    }
    return {totcnt, totcst};
  };

  auto chk = [&](ll D) {
    return ck(D).snd <= M;
  };

  auto ok = xk::binary_search(chk, 0, m + 1, false);

  auto [bought, used] = ck(ok);
  i128 remm = M - used;
  i128 nxt = ok + 1;
  i128 an = 0;
  each(l, r, ranges)
    if(l <= nxt && nxt <= r)
      an ++;

  i128 ans = (i128)K + bought +
             min(an, remm / nxt);

  wt((ll)ans);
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
