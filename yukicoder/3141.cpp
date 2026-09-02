#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#include<bits/stdc++.h>
using namespace std;
void*wmem;
char memarr[96000000];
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
inline void rd(string &x){
  char*buf = (char *)wmem;
  rd(buf);
  x = buf;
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
inline void wt_L(const char c[]){
  int i=0;
  for(i=0;c[i]!='\0';i++){
    my_putchar(c[i]);
  }
}
int main(){
  int i;
  wmem = memarr;
  int n;
  rd(n);
  string s;
  rd(s);
  if(n & 1){
    wt_L("No");
    wt_L('\n');
    return 0;
  }
  bool flg = 0;
  for(i=(0);i<(s.size() - 1);i++){
    if(s[i] == ')' && s[i + 1] == '('){
      flg = 1;
    }
  }
  if(flg){
    wt_L("Yes");
    wt_L('\n');
  }
  else{
    int cnt = 0;
    for(i=(0);i<(s.size());i++){
      if(s[i] == '('){
        cnt ++;
      }
      else{
        cnt --;
      }
      if(cnt < 0){
        wt_L("No");
        wt_L('\n');
        return 0;
      }
    }
    wt_L("Yes");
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
// int @n;
// string @s;
// 
// if(n & 1) wt("No"), return 0;
// bool flg = 0;
// rep(i, s.size() - 1) {
// 	if(s[i] == ')' && s[i + 1] == '(') flg = 1;
// }
// if(flg) wt("Yes");
// else {
// 	int cnt = 0;
// 	rep(i, s.size()) {
// 		if(s[i] == '(') cnt ++; else cnt --;
// 		if(cnt < 0) wt("No"), return 0;
// 	}
// 	wt("Yes");
// }
// 
