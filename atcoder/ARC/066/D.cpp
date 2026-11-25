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
  LL(N);
  AR<mm, 3> f{1, 0, 0};
  rrep(d, 0, 62) {
    bool one = (N >> d) & 1;
    AR<mm, 3> nf;
    if (one) {
      nf[0] += f[0];
      nf[1] += f[0];
      nf[1] += f[1];
      nf[2] += f[1] * 2;
    } else {
      nf[0] += f[0];
      nf[0] += f[1];
      nf[1] += f[1];
      nf[2] += f[1];
    }
    nf[2] += f[2] * 3;
    swap(f, nf);
  }
  wt((f[0] + f[1] + f[2]).val());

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
