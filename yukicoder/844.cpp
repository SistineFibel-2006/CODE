#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
template<class S, class T> inline S chmax(S &a, T b){
  if(a<b){
    a=b;
  }
  return a;
}
inline int my_getchar(){
  return getchar();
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
inline void rd(long long &x){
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
inline void my_putchar(const int k){
  putchar(k);
  if(k=='\n'){
    fflush(stdout);
  }
}
template<class T> inline void wt_L(const vector<T> &x);
template<class T> inline void wt_L(const set<T> &x);
template<class T> inline void wt_L(const multiset<T> &x);
template<class T1, class T2> inline void wt_L(const pair<T1,T2> x);
inline void wt_L(const char a){
  my_putchar(a);
}
inline void wt_L(long long x){
  int s=0;
  int m=0;
  char f[20];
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
int main(){
  int i, lhxun_Zi;
  using P = pair<int, long long>;
  using VP = vector<P>;
  int n;
  rd(n);
  int m;
  rd(m);
  long long a;
  rd(a);
  vector<VP> e(n + 1);
  for(lhxun_Zi=(0);lhxun_Zi<(m);lhxun_Zi++){
    int l;
    rd(l);
    int r;
    rd(r);
    long long x;
    rd(x);
    e[r].push_back({l, x});
  }
  vector<long long> f(n + 1, -4611686016279904256LL);
  f[0] = 0;
  long long mx = 0;
  for(i=(1);i<(n + 1);i++){
    f[i] = mx - a;
    for(auto x : e[i]){
      chmax(f[i], f[x.first - 1] + x.second - (i == n ? 0 : a));
    }
    chmax(mx, f[i]);
  }
  for(auto x : f){
    int i, lhxun_Zi;
    chmax(mx, x);
  }
  wt_L(mx);
  wt_L('\n');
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
// //interactive
// 
// using P = pair<int, ll>;
// using VP = vector<P>;
// 
// int @n, @m; ll @a;
// vector<VP> e(n + 1);
// rep(m) {
// 	int @l, @r; ll @x;
// 	e[r].push_back({l, x}); 
// } 
// 
// VLL f(n + 1, -ll_inf); // f_{i, j} := 到第 i 个位置，最后一刀在 (j, j + 1) 之间的最大贡献
// f[0] = 0;
// ll mx = 0;
// rep(i, 1, n + 1) {
// 	f[i] = mx - a;
// 	for(auto x : e[i]) {
// 		f[i] >?= f[x.first - 1] + x.second - (i == n ? 0 : a);
// 	}
// 	mx >?= f[i];
// }
// for(auto x : f) mx >?= x;
// wt(mx);
// 
