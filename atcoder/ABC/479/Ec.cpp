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
long long N;
vector<vector<int>> e;
vector<pair<int, int>> ed;
vector<long long> ord;
vector<long long> siz;
vector<long long> fa;
void dfs(int u){
  ord.push_back(u);
  for(auto v : e[u]){
    if(v != fa[u]){
      fa[v] = u;
      dfs(v);
      siz[u] += siz[v];
    }
  }
}
int main(){
  int i;
  rd(N);
  e.resize(N);
  ed.resize(N - 1);
  for(i=(0);i<(N - 1);i++){
    int u;
    rd(u);
    int v;
    rd(v);
    -- v;
    -- u;
    e[v].push_back(u);
    e[u].push_back(v);
    ed[i] = {v, u};
  }
  siz.assign(N, 1);
  fa.assign(N, -1);
  dfs(0);
  vector<long long> d(N);
  for(i=(0);i<(N - 1);i++){
    int u = ed[i].first;
    int v = ed[i].second;
    if(fa[v] != u){
      swap(u, v);
    }
    if(siz[v] * 2 > N){
      d[v] += i + 1;
    }
    else{
      d[0] += i + 1;
      d[v] -= i + 1;
    }
  }
  for(auto v : ord){
    int i;
    if(v){
      d[v] += d[fa[v]];
    }
  }
  wt_L(d);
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
// ll N;
// vector<vector<int>> e;
// vector<pair<int, int>> ed;
// vector<ll> ord, siz, fa; 
// 
// void dfs(int u) {
// 	ord.push_back(u);
// 	for(auto v : e[u]) if(v != fa[u]) {
// 		fa[v] = u;
// 		dfs(v);
// 		siz[u] += siz[v];
// 	}
// }
// 
// {
// 	rd(N);
// 	e.resize(N);
// 	ed.resize(N - 1);
// 	rep(i, N - 1) {
// 		int @u, @v; -- v, -- u;
// 		e[v].push_back(u);
// 		e[u].push_back(v);
// 		ed[i] = {v, u};
// 	}
// 	siz.assign(N, 1); fa.assign(N, -1);
// 	dfs(0);
// 
// 	vector<ll> d(N);
// 	rep(i, N - 1) {
// 		int u = ed[i].first, v = ed[i].second;
// 		if(fa[v] != u) swap(u, v);
// 		if(siz[v] * 2 > N) {
// 			d[v] += i + 1;
// 		} else {
// 			d[0] += i + 1;
// 			d[v] -= i + 1;
// 		}
// 	}
// 
// 	for(auto v : ord) if(v) d[v] += d[fa[v]];
// 
// 	wt(d);
// 
// }