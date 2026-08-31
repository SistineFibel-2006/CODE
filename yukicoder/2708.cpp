#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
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
const int dx[] = {0, 1};
const int dy[] = {1, 0};
int H;
int W;
char A[12][12]{};
long long ans = 0;
void dfs(int x, int y, int val){
  if(A[x][y] == 'o'){
    val += 1;
  }
  else if(A[x][y] == 'x'){
    val -= 1;
  }
  if(x == H - 1 && y == W - 1 && val >= 0){
    ans += 1;
    return;
  }
  if(val >= 0){
    int i;
    for(i=(0);i<(2);i++){
      int nx = x + dx[i];
      int ny = y + dy[i];
      if(nx >= 0 && nx < H && ny >= 0 && ny < W && A[nx][ny] != '#'){
        dfs(nx, ny, val);
      }
    }
  }
}
int main(){
  rd(H);
  rd(W);
  {
    int FJNsjZ7B;
    for(FJNsjZ7B=(0);FJNsjZ7B<(H);FJNsjZ7B++){
      {
        int Z8lEHcvz;
        for(Z8lEHcvz=(0);Z8lEHcvz<(W);Z8lEHcvz++){
          rd(A[FJNsjZ7B][Z8lEHcvz]);
        }
      }
    }
  }
  dfs(0, 0, 0);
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
// const int dx[] = {0, 1};
// const int dy[] = {1, 0};
// int H, W; 
// char A[12][12]{};
// ll ans = 0;
// void dfs(int x, int y, int val) {
// 	if(A[x][y] == 'o') val += 1;
// 	else if(A[x][y] == 'x') val -= 1;
// 	if(x == H - 1 && y == W - 1 && val >= 0) ans += 1, return;
// 	if(val >= 0) {
// 		rep(i, 2) {
// 			int nx = x + dx[i], ny = y + dy[i];
// 			if(nx >= 0 && nx < H && ny >= 0 && ny < W && A[nx][ny] != '#') dfs(nx, ny, val);
// 		}
// 	}
// }
// 
// {
// 	rd(H, W, A(H)(W));
// 	dfs(0, 0, 0);
// 	wt(ans);
// }