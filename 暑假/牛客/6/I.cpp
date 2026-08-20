#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
#define MD (998244353U)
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
long long n;
long long x;
struct Node{
  int v[4];
}
;
Node f[62][2][2];
int vis[62][2][2];
Node dfs(int now, int t, int c){
  int d;
  if(now == -1){
    Node res;
    if(c == 0){
      res.v[0] = 1;
      res.v[1] = 0;
      res.v[2] = 0;
      res.v[3] = 0;
    }
    else{
      res.v[0] = 0;
      res.v[1] = 0;
      res.v[2] = 0;
      res.v[3] = 0;
    }
    return res;
  }
  if(vis[now][t][c]){
    return f[now][t][c];
  }
  vis[now][t][c] = 1;
  Node res = {{0, 0, 0, 0}};
  int limit = t ? ((n >> now) & 1) : 1;
  int xbit = (x >> now) & 1;
  for(d=(0);d<(limit + 1);d++){
    int nc;
    for(nc=(0);nc<(2);nc++){
      int s = d + xbit + nc;
      int q = s >> 1;
      int r = s & 1;
      if (q != c){
        continue;
      }
      int nt = t && (d == limit);
      Node nxt = dfs(now - 1, nt, nc);
      if (nxt.v[0] == 0){
        continue;
      }
      res.v[0] += nxt.v[0];
      res.v[0] %= MD;
      res.v[1] += nxt.v[1] + d * nxt.v[0];
      res.v[1] %= MD;
      res.v[2] += nxt.v[2] + r * nxt.v[0];
      res.v[2] %= MD;
      res.v[3] += nxt.v[3];
      res.v[3] %= MD;
      res.v[3] += d * nxt.v[2];
      res.v[3] %= MD;
      res.v[3] += r * nxt.v[1];
      res.v[3] %= MD;
      res.v[3] += (d & r) * nxt.v[0];
      res.v[3] %= MD;
    }
  }
  f[now][t][c] = res;
  return res;
}
int main(){
  int djQeACzd;
  int T;
  rd(T);
  for(djQeACzd=(0);djQeACzd<(T);djQeACzd++){
    rd(n);
    rd(x);
    memset(vis, 0, sizeof(vis));
    Node ans = dfs(61, 1, 0);
    wt_L(ans.v[3]);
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
// #define MD 998244353
// 
// ll n, x;
// 
// struct Node {
//   int v[4];
// };
// 
// Node f[62][2][2];
// int vis[62][2][2];
// 
// Node dfs(int now, int t, int c) {
//   if(now == -1) {
//     Node res;
//     if(c == 0) {
//       res.v[0] = 1;
//       res.v[1] = 0;
//       res.v[2] = 0;
//       res.v[3] = 0;
//     }else {
//       res.v[0] = 0;
//       res.v[1] = 0;
//       res.v[2] = 0;
//       res.v[3] = 0;
//     }
//     return res;
//   }
//   
//   if(vis[now][t][c]) return f[now][t][c];
//   vis[now][t][c] = 1;
//   
//   Node res = {{0, 0, 0, 0}};
//   
//   int limit = t ? ((n >> now) & 1) : 1;
//   int xbit = (x >> now) & 1;
//   
//   rep(d, limit + 1) {
//     rep(nc, 2) {
//       int s = d + xbit + nc;
//       int q = s >> 1;
//       int r = s & 1;
// 
//       if (q != c) continue;
//       
//       int nt = t && (d == limit);
//       Node nxt = dfs(now - 1, nt, nc);
//       if (nxt.v[0] == 0) continue;
// 
//       res.v[0] += nxt.v[0];
//       res.v[0] %= MD;
// 
//       res.v[1] += nxt.v[1] + d * nxt.v[0];
//       res.v[1] %= MD;
//       
//       res.v[2] += nxt.v[2] + r * nxt.v[0];
//       res.v[2] %= MD;
// 
//       res.v[3] += nxt.v[3];
//       res.v[3] %= MD;
//       res.v[3] += d * nxt.v[2];
//       res.v[3] %= MD;
//       res.v[3] += r * nxt.v[1];
//       res.v[3] %= MD;
//       res.v[3] += (d & r) * nxt.v[0];
//       res.v[3] %= MD;
//     }
//   }
//   
//   f[now][t][c] = res;
//   return res;
// }
// 
// {
//   int @T;
//   rep(T) {
//     rd(n, x);
//     memset(vis, 0, sizeof(vis));
//     
//     Node ans = dfs(61, 1, 0);
//     wt(ans.v[3]);
//   }
// }
