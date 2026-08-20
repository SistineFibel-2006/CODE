#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
#define MD (998244353U)
#define MINT_W (32U)
#define MINT_R (301989884U)
#define MINT_RR (932051910U)
#define MINT_MDNINV (998244351U)
template<class T> struct cLtraits_identity{
  using type = T;
}
;
template<class T> using cLtraits_try_make_signed =
  typename conditional<
    is_integral<T>::value,
    make_signed<T>,
    cLtraits_identity<T>
    >::type;
template <class S, class T> struct cLtraits_common_type{
  using tS = typename cLtraits_try_make_signed<S>::type;
  using tT = typename cLtraits_try_make_signed<T>::type;
  using type = typename common_type<tS,tT>::type;
}
;
template<class S, class T> inline auto max_L(S a, T b)
-> typename cLtraits_common_type<S,T>::type{
  return (typename cLtraits_common_type<S,T>::type) a >= (typename cLtraits_common_type<S,T>::type) b ? a : b;
}
struct Mint{
  unsigned val;
  Mint(){
    val=0;
  }
  Mint(int a){
    val = mulR(a);
  }
  Mint(unsigned a){
    val = mulR(a);
  }
  Mint(long long a){
    val = mulR(a);
  }
  Mint(unsigned long long a){
    val = mulR(a);
  }
  inline unsigned mulR(unsigned a){
    return (unsigned long long)a*MINT_R%MD;
  }
  inline unsigned mulR(int a){
    if(a < 0){
      a = a%((int)MD)+(int)MD;
    }
    return mulR((unsigned)a);
  }
  inline unsigned mulR(unsigned long long a){
    return mulR((unsigned)(a%MD));
  }
  inline unsigned mulR(long long a){
    a %= (int)MD;
    if(a < 0){
      a += MD;
    }
    return mulR((unsigned)a);
  }
  inline unsigned reduce(unsigned T){
    unsigned m = T * MINT_MDNINV;
    unsigned t = (unsigned)((T + (unsigned long long)m*MD) >> MINT_W);
    if(t >= MD){
      t -= MD;
    }
    return t;
  }
  inline unsigned reduce(unsigned long long T){
    unsigned m = (unsigned)T * MINT_MDNINV;
    unsigned t = (unsigned)((T + (unsigned long long)m*MD) >> MINT_W);
    if(t >= MD){
      t -= MD;
    }
    return t;
  }
  inline unsigned get(){
    return reduce(val);
  }
  inline Mint &operator++(){
    (*this) += 1;
    return *this;
  }
  inline Mint &operator--(){
    (*this) -= 1;
    return *this;
  }
  inline Mint operator++(int a){
    Mint res(*this);
    (*this) += 1;
    return res;
  }
  inline Mint operator--(int a){
    Mint res(*this);
    (*this) -= 1;
    return res;
  }
  inline Mint &operator+=(Mint a){
    val += a.val;
    if(val >= MD){
      val -= MD;
    }
    return *this;
  }
  inline Mint &operator-=(Mint a){
    if(val < a.val){
      val = val + MD - a.val;
    }
    else{
      val -= a.val;
    }
    return *this;
  }
  inline Mint &operator*=(Mint a){
    val = reduce((unsigned long long)val*a.val);
    return *this;
  }
  inline Mint &operator/=(Mint a){
    return *this *= a.inverse();
  }
  inline Mint operator+(Mint a){
    return Mint(*this)+=a;
  }
  inline Mint operator-(Mint a){
    return Mint(*this)-=a;
  }
  inline Mint operator*(Mint a){
    return Mint(*this)*=a;
  }
  inline Mint operator/(Mint a){
    return Mint(*this)/=a;
  }
  inline Mint operator+(int a){
    return Mint(*this)+=Mint(a);
  }
  inline Mint operator-(int a){
    return Mint(*this)-=Mint(a);
  }
  inline Mint operator*(int a){
    return Mint(*this)*=Mint(a);
  }
  inline Mint operator/(int a){
    return Mint(*this)/=Mint(a);
  }
  inline Mint operator+(long long a){
    return Mint(*this)+=Mint(a);
  }
  inline Mint operator-(long long a){
    return Mint(*this)-=Mint(a);
  }
  inline Mint operator*(long long a){
    return Mint(*this)*=Mint(a);
  }
  inline Mint operator/(long long a){
    return Mint(*this)/=Mint(a);
  }
  inline Mint operator-(void){
    Mint res;
    if(val){
      res.val=MD-val;
    }
    else{
      res.val=0;
    }
    return res;
  }
  inline operator bool(void){
    return val!=0;
  }
  inline operator int(void){
    return get();
  }
  inline operator long long(void){
    return get();
  }
  inline Mint inverse(){
    int a = val;
    int b = MD;
    int u = 1;
    int v = 0;
    int t;
    Mint res;
    while(b){
      t = a / b;
      a -= t * b;
      swap(a, b);
      u -= t * v;
      swap(u, v);
    }
    if(u < 0){
      u += MD;
    }
    res.val = (unsigned long long)u*MINT_RR % MD;
    return res;
  }
  inline Mint pw(unsigned long long b){
    Mint a(*this);
    Mint res;
    res.val = MINT_R;
    while(b){
      if(b&1){
        res *= a;
      }
      b >>= 1;
      a *= a;
    }
    return res;
  }
  inline bool operator==(int a){
    return mulR(a)==val;
  }
  inline bool operator!=(int a){
    return mulR(a)!=val;
  }
}
;
inline Mint operator+(int a, Mint b){
  return Mint(a)+=b;
}
inline Mint operator-(int a, Mint b){
  return Mint(a)-=b;
}
inline Mint operator*(int a, Mint b){
  return Mint(a)*=b;
}
inline Mint operator/(int a, Mint b){
  return Mint(a)/=b;
}
inline Mint operator+(long long a, Mint b){
  return Mint(a)+=b;
}
inline Mint operator-(long long a, Mint b){
  return Mint(a)-=b;
}
inline Mint operator*(long long a, Mint b){
  return Mint(a)*=b;
}
inline Mint operator/(long long a, Mint b){
  return Mint(a)/=b;
}
inline int my_getchar(){
  static char buf[1048576];
  static int s = 1048576;
  static int e = 1048576;
  if(s == e && e == 1048576){
    e = fread(buf, 1, 1048576, stdin);
    s = 0;
  }
  if(s == e){
    return EOF;
  }
  return buf[s++];
}
inline void rd(int &x){
  int k;
  int m=0;
  x=0;
  for(;;){
    k = my_getchar();
    if(k=='-'){
      m=1;
      break;
    }
    if('0'<=k&&k<='9'){
      x=k-'0';
      break;
    }
  }
  for(;;){
    k = my_getchar();
    if(k<'0'||k>'9'){
      break;
    }
    x=x*10+k-'0';
  }
  if(m){
    x=-x;
  }
}
struct MY_WRITER{
  char buf[1048576];
  int s;
  int e;
  MY_WRITER(){
    s = 0;
    e = 1048576;
  }
  ~MY_WRITER(){
    if(s){
      fwrite(buf, 1, s, stdout);
    }
  }
}
;
MY_WRITER MY_WRITER_VAR;
void my_putchar(int a){
  if(MY_WRITER_VAR.s == MY_WRITER_VAR.e){
    fwrite(MY_WRITER_VAR.buf, 1, MY_WRITER_VAR.s, stdout);
    MY_WRITER_VAR.s = 0;
  }
  MY_WRITER_VAR.buf[MY_WRITER_VAR.s++] = a;
}
template<class T> inline void wt_L(const vector<T> &x);
template<class T> inline void wt_L(const set<T> &x);
template<class T> inline void wt_L(const multiset<T> &x);
template<class T1, class T2> inline void wt_L(const pair<T1,T2> x);
inline void wt_L(const char a){
  my_putchar(a);
}
inline void wt_L(int x){
  int s=0;
  int m=0;
  char f[10];
  if(x<0){
    m=1;
    x=-x;
  }
  while(x){
    f[s++]=x%10;
    x/=10;
  }
  if(!s){
    f[s++]=0;
  }
  if(m){
    my_putchar('-');
  }
  while(s--){
    my_putchar(f[s]+'0');
  }
}
inline void wt_L(Mint x){
  int i;
  i = (int)x;
  wt_L(i);
}
int a[5010];
void solve(){
  int i;
  int n;
  rd(n);
  int m;
  rd(m);
  {
    int PiIOrLma;
    for(PiIOrLma=(0);PiIOrLma<(m);PiIOrLma++){
      rd(a[PiIOrLma]);
    }
  }
  for(i=(0);i<(m);i++){
    if(a[i] >= 2 * n){
      wt_L(0);
      wt_L('\n');
      return;
    }
  }
  vector<bool> vis(2 * n, 0);
  for(i=(0);i<(m);i++){
    vis[a[i]] = 1;
  }
  vector<Mint> f(n + 1, 0);
  f[0] = 1;
  for(i=(1);i<(2 * n);i++){
    int j;
    vector<Mint> nf(n + 1, 0);
    for(j=(0);j<(n + 1);j++){
      if(f[j] == 0){
        continue;
      }
      if(vis[i]){
        if(j < n){
          nf[j + 1] = nf[j + 1] + f[j];
        }
      }
      else{
        nf[j] = nf[j] + f[j];
        if(j < n){
          nf[j + 1] = nf[j + 1] + f[j];
        }
      }
    }
    for(int k = 0; k <max_L(max_L(0, i - n), (i + 1) / 2)&& k < n + 1; k ++){
      int j;
      nf[k] = 0;
    }
    f = move(nf);
  }
  wt_L(f[n]);
  wt_L('\n');
}
int main(){
  int o8AZ1iEn;
  int t;
  rd(t);
  for(o8AZ1iEn=(0);o8AZ1iEn<(t);o8AZ1iEn++){
    solve();
  }
  return 0;
}
template<class T> inline void wt_L(const vector<T> &x){
  int fg = 0;
  for(auto a : x){
    if(fg){
      my_putchar(' ');
    }
    fg = 1;
    wt_L(a);
  }
}
template<class T> inline void wt_L(const set<T> &x){
  int fg = 0;
  for(auto a : x){
    if(fg){
      my_putchar(' ');
    }
    fg = 1;
    wt_L(a);
  }
}
template<class T> inline void wt_L(const multiset<T> &x){
  int fg = 0;
  for(auto a : x){
    if(fg){
      my_putchar(' ');
    }
    fg = 1;
    wt_L(a);
  }
}
template<class T1, class T2> inline void wt_L(const pair<T1,T2> x){
  wt_L(x.first);
  my_putchar(' ');
  wt_L(x.second);
}
// cLay version 20250224-1

// --- original code ---
// //no-unlocked
// 
// #define MD 998244353
// int a[5010];
// 
// void solve() {
// 	int @n, @m; rd(a(m));
// 	rep(i, m) if(a[i] >= 2 * n) wt(0), return;
// 	vector<bool> vis(2 * n, 0); 
// 	rep(i, m) vis[a[i]] = 1;
// 
// 	vector<Mint> f(n + 1, 0); f[0] = 1;
// 
// 	rep(i, 1, 2 * n) {
// 		vector<Mint> nf(n + 1, 0);
// 		rep(j, n + 1) {
// 			if(f[j] == 0) continue;
// 			if(vis[i]) {
// 				if(j < n) nf[j + 1] = nf[j + 1] + f[j];
// 			} else {
// 				nf[j] = nf[j] + f[j]; //选
// 				if(j < n) nf[j + 1] = nf[j + 1] + f[j];
// 			}
// 		}
// 
// 		for(int k = 0; k < max(max(0, i - n), (i + 1) / 2) && k < n + 1; k ++)
// 			nf[k] = 0;
// 
// 		// wt(nf);
// 
// 		f = move(nf);
// 
// 	}
// 	wt(f[n]);
// 
// }
// 
// {
// 	int @t;
// 	rep(t) solve();
// }