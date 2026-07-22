#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N = 30, bit = 30;
 
ll p[35];
void insert(ll k) {
	for(ll i=bit;i>=0;i--) {
		if(!(k >> i & 1)) continue;
		if(!p[i]) return p[i] = k, void();
		k ^= p[i];
	}
}


int main() {
	int t; cin >> t;
	for(;t; t --) {
		memset(p, 0, sizeof p);
		int n; cin >> n;
		ll Sum = 0, ans1 = 0, ans2 = 0;
		ll a[n];
		for(int i = 0; i < n; i ++) {
			ll x; cin >> a[i]; x = a[i];
			Sum ^= x;
		}

		ll msk = ~Sum;
		for(int i = 0; i < n; i ++) insert(a[i] & msk);

		ll ans = 0;
		for(int i = bit; i >= 0; i --) {
			// if(!(Sum >> i & 1)) {
				if((ans ^ p[i]) > ans) ans ^= p[i];
			// }
		}

		cout << (ans << 1) + (Sum) << '\n';

	}
	return 0;
}
