#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
#define MD (1000000007U)
inline int my_getchar(){
  return getchar();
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
long long f[1000000 + 2][10];
int main(){
  int i;
  long long N;
  rd(N);
  for(i=(0);i<(10);i++){
    f[1][i] = 1;
  }
  for(i=(1);i<(N + 1);i++){
    int j;
    for(j=(0);j<(10);j++){
      int k;
      for(k=(0);k<(j + 1);k++){
        (f[i + 1][j] += f[i][k]) %= MD;
      }
    }
  }
  long long ans = 0;
  vector<long long> ck;
  for(i=(0);i<(10);i++){
    ck.push_back(f[N][i]);
  }
  wt_L(ck);
  wt_L('\n');
  for(i=(0);i<(10);i++){
    (ans += ck[i]) %= MD;
  }
  wt_L(ans);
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
// ll f[1d6 + 2][10];
// {
// 	ll @N;
// 	rep(i, 10) f[1][i] = 1;
// 	rep(i, 1, N + 1) {
// 		rep(j, 10) rep(k, j + 1) (f[i + 1][j] += f[i][k]) %= MD;
// 	}
// 	ll ans = 0;
// 	// rep(i, 10) (ans += f[N][i]) %= MD;
// 	// wt(ans);
// 	VLL ck;
// 	rep(i, 10) ck.push_back(f[N][i]);
// 	wt(ck);
// 	rep(i, 10) (ans += ck[i]) %= MD;
// 	wt(ans);
// }
// 
// /*
// 	f_{i,j} = 进行到第 i 位时，且当前位置可以是数字 j 的方案数
// 
// */