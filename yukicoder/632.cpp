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
int main(){
  {
    int i;
    char a[3];
    {
      int PiIOrLma;
      for(PiIOrLma=(0);PiIOrLma<(3);PiIOrLma++){
        rd(a[PiIOrLma]);
      }
    }
    int po = -1;
    for(i=(0);i<(3);i++){
      if(a[i] == '?'){
        po = i;
      }
    }
    bool f = 0;
    bool f1 = 0;
    a[po] = '1';
    if((a[0] > a[1] && a[2] > a[1]) || (a[0] < a[1] && a[2] < a[1])){
      f = 1;
    }
    a[po] = '4';
    if((a[0] > a[1] && a[2] > a[1]) || (a[0] < a[1] && a[2] < a[1])){
      f1 = 1;
    }
    if(f1 && f){
      wt_L(14);
      wt_L('\n');
    }
    else if(f1){
      wt_L(4);
      wt_L('\n');
    }
    else{
      wt_L(1);
      wt_L('\n');
    }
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
// {
// 	char @a[3];
// 	int po = -1;
// 	rep(i, 3) if(a[i] == '?') po = i;
// 	bool f = 0, f1 = 0;
// 	a[po] = '1';
// 	if((a[0] > a[1] && a[2] > a[1]) || (a[0] < a[1] && a[2] < a[1])) f = 1;
// 	a[po] = '4';
// 	if((a[0] > a[1] && a[2] > a[1]) || (a[0] < a[1] && a[2] < a[1])) f1 = 1;
// 	if(f1 && f) wt(14);
// 	else if(f1) wt(4);
// 	else wt(1);
// }