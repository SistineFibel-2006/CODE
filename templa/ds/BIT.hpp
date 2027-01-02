struct BIT {
   vector<ll> a;
   BIT(ll n) : a(n + 1) {}
   void add(ll i, ll x) {  // A[i] += x
      i++;
      while(i < sz(a)) {
         a[i] += x;
         i += i & -i;
      }
   }
   ll sum(ll r) {
      ll s = 0;
      while(r) {
         s += a[r];
         r -= r & -r;
      }
      return s;
   }
   ll sum(ll l, ll r) {  // sum of A[l, r)
      return sum(r) - sum(l);
   }
};

struct RangeBIT { 
   BIT b1, b2;
   RangeBIT(int n = 0) : b1(n), b2(n) {}
   void add(int l, int r, ull x) { // A[l, r) += x
      b1.add(l, x), b1.add(r, 0 - x);
      b2.add(l, x * l), b2.add(r, - x * r);
   }
   ull pre(int x) { // sum A[0, r)
      return b1.que(x) * x - b2.que(x);
   }
   ull que(int l, int r){  // A[l, r)
      return pre(r) - pre(l);
   }
};
// \sum_{i = 1}^p \sum_{j = 1}^i d_j
// = (p + 1)\sum_{j = 1}^p d_j - \sum_{j = 1}^p j * d_j