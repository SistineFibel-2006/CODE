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
template <typename F> long long binary_search(F check, long long ok, long long ng, bool check_ok = true){
  if (check_ok){
    assert(check(ok));
  }
  while (llabs(ok - ng) > 1){
    auto x = (ng + ok) / 2;
    (check(x) ? ok : ng) = x;
  }
  return ok;
}
long long a;
long long b;
bool check(int x){
  if((b + x) % (a + x) == 0){
    return 1;
  }
  else{
    return 0;
  }
}
int main(){
  int FJNsjZ7B;
  int t;
  rd(t);
  for(FJNsjZ7B=(0);FJNsjZ7B<(t);FJNsjZ7B++){
    rd(a);
    rd(b);
    long long ans = binary_search(check, 0, 4611686016279904256LL / 2);
    wt_L(ans);
    wt_L('\n');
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
// 
// template <typename F>
// ll binary_search(F check, ll ok, ll ng, bool check_ok = true) {
//   if (check_ok) assert(check(ok));
//   while (llabs(ok - ng) > 1) {
//     auto x = (ng + ok) / 2;
//     (check(x) ? ok : ng) = x;
//   }
//   return ok;
// }
// 
// ll a, b;
// 
// bool check(int x) {
// 	if((b + x) % (a + x) == 0) return 1;
// 	else return 0;
// }
// 
// {
// 	int @t;
// 	rep(t) {
// 		rd(a, b);
// 		ll ans = binary_search(check, 0, ll_inf / 2);
// 		wt(ans);
// 	}
// }