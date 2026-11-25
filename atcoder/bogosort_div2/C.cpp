#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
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
inline void rd(char &c){
  int i;
  for(;;){
    i = my_getchar();
    if(i!=' '&&i!='\n'&&i!='\r'&&i!='\t'&&i!=EOF){
      break;
    }
  }
  c = i;
}
inline int rd(char c[]){
  int i;
  int sz = 0;
  for(;;){
    i = my_getchar();
    if(i!=' '&&i!='\n'&&i!='\r'&&i!='\t'&&i!=EOF){
      break;
    }
  }
  c[sz++] = i;
  for(;;){
    i = my_getchar();
    if(i==' '||i=='\n'||i=='\r'||i=='\t'||i==EOF){
      break;
    }
    c[sz++] = i;
  }
  c[sz]='\0';
  return sz;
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
#define sz(X) ((long long)(size(X)))
void solve(){
  int i;
  char S[500000 + 10];
  rd(S);
  long long K;
  rd(K);
  long long N = strlen(S);
  int v[500000 + 10] = {0};
  long long x = 0;
  long long ans = 0;
  for(i=(0);i<(N - 2);i++){
    if(S[i] == S[i + 2]){
      v[i] ++;
    }
  }
  for(i=(0);i<(N - 2);i++){
    x += v[i];
    if(v[i]){
      ans += x;
    }
    if(i - K + 3 >= 0){
      x -= v[i - K + 3];
    }
  }
  wt_L(ans);
  wt_L('\n');
}
int main(){
  int u3i2CbaN;
  int T;
  rd(T);
  for(u3i2CbaN=(0);u3i2CbaN<(T);u3i2CbaN++){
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
// //interactive 
// 
// #define sz(X) ((long long)(size(X)))
// void solve() {
// 	char S[5d5 + 10];
// 	rd(S);
// 	ll @K;
// 	ll N = strlen(S);
// 	int v[5d5 + 10] = {0};
// 	ll x = 0, ans = 0;
// 	rep(i, N - 2) if(S[i] == S[i + 2]) v[i] ++;
// 	rep(i, N - 2) {
// 		x += v[i];
// 		if(v[i]) ans += x;
// 		if(i - K + 3 >= 0) x -= v[i - K + 3];
//  	}
// 	wt(ans);
// 
// 
// }
// 
// {
// 	int @T;
// 	rep(T) {
// 		solve();
// 	}	
// }