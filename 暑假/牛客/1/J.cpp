#include <bits/stdc++.h>
#include <functional>
#include <unordered_map>
using namespace std;
// #include "atcoder/all"
namespace atcoder{}
using namespace atcoder;

namespace SistineFibel{
    // #define all(x) (x).begin(),(x).end()
    #define return(statement) return (statement),void();
    // bool YON(bool a,bool upp=false){if(a){std::cout<<(upp?"YES\n":"Yes\n");}else{std::cout<<(upp?"NO\n":"No\n");}return a;}
    using I = int;
    using i32 = int;
    using i64 = long long;
    using u32 = unsigned int;
    using u64 = unsigned long long;
    using Int = long long;
    using ll = long long;
    using ld = long double;
    using ull = unsigned long long;
    using uint = unsigned;
    using pii = pair<int, int>;
    using pll = pair<ll, ll>;
    using pdd = pair<ld, ld>;
    using tuplis = array<ll, 3>;
    template<class T> using pq = priority_queue<T, vector<T>, greater<T>>;
    const ll LINF=0x1fffffffffffffff;
    const ll MINF=0x7fffffffffff;
    const int INF=0x3fffffff;
    const int MOD=1000000007;
    const int MODD=998244353;
    const ld DINF=INFINITY;
    const ld PI=3.14159265358979323846;
    const ll dx[] = {0, 1, 0, -1, 1, -1, 1, -1};
    const ll dy[] = {1, 0, -1, 0, 1, 1, -1, -1};
    #define overload5(a,b,c,d,e,name,...) name
    #define overload4(a,b,c,d,name,...) name
    #define overload3(a,b,c,name,...) name
    #define rep1(n) rep2(_,n)
    #define rep2(i,n) rep3(i,0,n)
    #define rep3(i,a,b) for(ll i=a;i<(b);i++)
    #define rep4(i,a,b,c) for(ll i=a;i<(b);i+=(c))
    #define rep(...) overload4(__VA_ARGS__,rep4,rep3,rep2,rep1)(__VA_ARGS__)
    #define rrep1(n) rrep2(_,n)
    #define rrep2(i,n) for(ll i=n;i--;)
    #define rrep3(i,a,b) for(ll i=b;i-->(a);)
    #define rrep(...) overload3(__VA_ARGS__,rrep3,rrep2,rrep1)(__VA_ARGS__)
    #define each1(i,a) for(auto&&i:a)
    #define each2(x,y,a) for(auto&&[x,y]:a)
    #define each3(x,y,z,a) for(auto&&[x,y,z]:a)
    #define each4(w,x,y,z,a) for(auto&&[w,x,y,z]:a)
    #define each(...) overload5(__VA_ARGS__,each4,each3,each2,each1)(__VA_ARGS__)
    #define all1(i) begin(i),end(i)
    #define all2(i,a) begin(i),begin(i)+a
    #define all3(i,a,b) begin(i)+a,begin(i)+b
    #define all(...) overload3(__VA_ARGS__,all3,all2,all1)(__VA_ARGS__)
    #define rall1(i) rbegin(i),rend(i)
    #define rall2(i,a) rbegin(i),rbegin(i)+a
    #define rall3(i,a,b) rbegin(i)+a,rbegin(i)+b
    #define rall(...) overload3(__VA_ARGS__,rall3,rall2,rall1)(__VA_ARGS__)
    #define sum(...) accumulate(all(__VA_ARGS__),0LL)
    #define dsum(...) accumulate(all(__VA_ARGS__),0.0L)
    #define Msum(...) accumulate(all(__VA_ARGS__),mint{})
    #define elif else if
    #define INT(...) int __VA_ARGS__;in(__VA_ARGS__)
    #define LL(...) ll __VA_ARGS__;in(__VA_ARGS__)
    #define ULL(...) ull __VA_ARGS__;in(__VA_ARGS__)
    #define STR(...) string __VA_ARGS__;in(__VA_ARGS__)
    #define CHR(...) char __VA_ARGS__;in(__VA_ARGS__)
    #define DBL(...) double __VA_ARGS__;in(__VA_ARGS__)
    #define LD(...) ld __VA_ARGS__;in(__VA_ARGS__)
    #define vec(type,name,...) vector<type>name(__VA_ARGS__)
    #define arr(type,name,size) array<type,size>name
    #define VEC(type,name,size) vector<type>name(size);in(name)
    #define ARR(type,name,size) array<type,size>name;in(name)
    #define vv(type,name,h,...) vector name(h,vector<type>(__VA_ARGS__))
    #define VV(type,name,h,w) vector name(h,vector<type>(w));in(name)
    #define vvv(type,name,h,w,...) vector name(h,vector(w,vector<type>(__VA_ARGS__)))    

    template<class T> ll sz(const T& a){ return size(a); }
    template<class T, class U> ll count(const T& a, const U& b){ return count(all(a), b); }
    template<class T, class F> ll count_if(const T& a, F b){ return count_if(all(a), b); }
    template<class T, class F> void filter(T& a, F b){ a.erase(remove_if(all(a), not_fn(b)), a.end()); }
    template<class T, class F = less<>> void sor(T& a, F b = F{}){ sort(all(a), b); }
    template<class T> void rev(T& a){ reverse(all(a)); }
    template<class T> void uniq(T& a){ sor(a); a.erase(unique(all(a)), end(a)); }
    ll popcnt(ull a){ return __builtin_popcountll(a); }
    ll intpow(ll a, ll b){ ll ans = 1; while(b){ if(b & 1) ans *= a; a *= a; b /= 2; } return ans; }
    ll modpow(ll a, ll b, ll p){ ll ans = 1; while(b){ if(b & 1) (ans *= a) %= p; (a *= a) %= p; b /= 2; } return ans; }
    template<class T> T div_floor(T a, T b) { return a / b - ((a ^ b) < 0 && a % b); }
    template<class T> T div_ceil(T a, T b) { return a / b + ((a ^ b) > 0 && a % b); }
    template<class T> bool chmin(T& a, const T& b){ return a > b ? a = b, 1 : 0; }
    template<class T> bool chmax(T& a, const T& b){ return a < b ? a = b, 1 : 0; }
    template<class T, class U> bool chmin(T& a, const U& b){ return a > b ? a = b, 1 : 0; }
    template<class T, class U> bool chmax(T& a, const U& b){ return a < b ? a = b, 1 : 0; }
    vector<ll> iota(ll n, ll begin = 0){ vector<ll> a(n); iota(a.begin(), a.end(), begin); return a; }
    vector<pll> factor(ull x){ vector<pll> ans; for(ull i = 2; i * i <= x; i++) if(x % i == 0){ ans.push_back({i, 1}); while((x /= i) % i == 0) ans.back().second++; } if(x != 1) ans.push_back({x, 1}); return ans; }
    // vector<ll> divisor(ull x){ vector<ll> ans; for(ull i = 1; i * i <= x; i++) if(x % i == 0) ans.push_back(i); rrep(i, ans.size() - (ans.back() * ans.back() == x)) ans.push_back(x / ans[i]); return ans; }
    template<class T> unordered_map<T, ll> press(vector<T> a){ uniq(a); unordered_map<T, ll> ans; rep(i, a.size()) ans[a[i]] = i; return ans; }
    template<class T> auto run_press(const T& a){ vector<pair<decay_t<decltype(a[0])>, ll>> ans; each(x, a){ if(ans.empty() || ans.back().first != x) ans.emplace_back(x, 1); else ans.back().second++; } return ans; }
    
    template<class... Ts> void in(Ts&... t);
    [[maybe_unused]] void print(){}
    template<class T, class... Ts> void print(const T& t, const Ts&... ts);
    template<class... Ts> void out(const Ts&... ts){ print(ts...); cout << '\n'; }
    namespace IO{
        #define VOID(a) decltype(void(a))
        struct S{ S(){ cin.tie(nullptr)->sync_with_stdio(0); fixed(cout).precision(12); } }S;
        template<int I> struct P : P<I-1>{};
        template<> struct P<0>{};
        template<class T> void i(T& t){ i(t, P<3>{}); }
        void i(vector<bool>::reference t, P<3>){ int a; i(a); t = a; }
        template<class T> auto i(T& t, P<2>) -> VOID(cin >> t){ cin >> t; }
        template<class T> auto i(T& t, P<1>) -> VOID(begin(t)){ for(auto&& x : t) i(x); }
        template<class T, size_t... idx> void ituple(T& t, index_sequence<idx...>){ in(get<idx>(t)...); }
        template<class T> auto i(T& t, P<0>) -> VOID(tuple_size<T>{}){ ituple(t, make_index_sequence<tuple_size<T>::value>{}); }
        template<class T> void o(const T& t){ o(t, P<4>{}); }
        template<size_t N> void o(const char (&t)[N], P<4>){ cout << t; }
        template<class T, size_t N> void o(const T (&t)[N], P<3>){ o(t[0]); for(size_t i = 1; i < N; i++){ o(' '); o(t[i]); } }
        template<class T> auto o(const T& t, P<2>) -> VOID(cout << t){ cout << t; }
        template<class T> auto o(const T& t, P<1>) -> VOID(begin(t)){ bool first = 1; for(auto&& x : t) { if(first) first = 0; else o(' '); o(x); } }
        template<class T, size_t... idx> void otuple(const T& t, index_sequence<idx...>){ print(get<idx>(t)...); }
        template<class T> auto o(T& t, P<0>) -> VOID(tuple_size<T>{}){ otuple(t, make_index_sequence<tuple_size<T>::value>{}); }
        #undef VOID
    }
    template<class... Ts> void in(Ts&... t){ (IO::i(t), ...); }
    template<class T, class... Ts> void print(const T& t, const Ts&... ts){ IO::o(t); (IO::o((cout << ' ', ts)), ...); }
    #undef unpack
    constexpr ll debug_const(ll judge, ll debug) {
    #ifdef DEBUG
        return debug;
    #else
        return judge;
    #endif
    }
    #ifdef DEBUG
    ll __lg(ull x){ return 63 - __builtin_clzll(x); }
    #define debug(...) { print(#__VA_ARGS__); print(":"); out(__VA_ARGS__); }
    #else
    #define debug(...) void(0)
    #endif
    
    template<class T>
    using v = vector<T>; 
    template<class T, std::size_t N>
    using a = array<T, N>;
    template <typename T>
    T pop(deque<T> &que) {
      T a = que.front();
      que.pop_front();
      return a;
    }
    template <class T, class Container, class Compare>
    T pop(priority_queue<T, Container, Compare> &que) {
      T a = que.top();
      que.pop();
      return a;
    }
    template <typename T>
    T pop(v<T> &que) {
      T a = que.back();
      que.pop_back();
      return a;
    }
    template <typename T>
    T pop(stack<T> &que) {
      T a = que.top();
      que.pop();
      return a;
    }
    #define YESNO(yes,no) void yes(bool i = 1){ out(i?#yes:#no); } void no(){ out(#no); }
    YESNO(first, second)
    YESNO(First, Second)
    YESNO(Yes, No)
    YESNO(YES, NO)
    YESNO(possible, impossible)
    YESNO(Possible, Impossible)
    YESNO(POSSIBLE, IMPOSSIBLE)

    template <typename F>
    ll binary_search(F check, ll ok, ll ng, bool check_ok = true) {
      if (check_ok) assert(check(ok));
      while (llabs(ok - ng) > 1) {
        auto x = (ng + ok) / 2;
        (check(x) ? ok : ng) = x;
      }
      return ok;
    }
    template <typename F>
    double binary_search_real(F check, double ok, double ng, int iter = 100) {
      rep(iter) {
        double x = (ok + ng) / 2;
        (check(x) ? ok : ng) = x;
      }
      double ans = (ok + ng) / 2;
      return ans;
    }
    template <typename T, typename U>
    v<T> cumsum(const v<U> &A, int off = 1) {
      int N = A.size();
      v<T> B(N + 1);
      rep(i, N) { B[i + 1] = B[i] + A[i]; }
      if (off == 0) B.erase(B.begin());
      return B;
    }
    #ifndef DEBUG 
      #define assert(x) (void(0))
    #endif 
} //NAMESPCACE SistineFibel
using namespace SistineFibel;
#define pb push_back
#define em emplace_back
#define fst first
#define snd second
#define is insert
#define dbg debug
#define as(...) assert(__VA_ARGS__)
#define el '\n'


typedef pii C;  // Number 1-13 , Color = 0/1/2/3 C/D/H/S

bool colorc(C a, C b) {return a.snd < b.snd;}
map<a<int, 6>, v<I>> settocards;

int cmpa(a<int, 6> c, a<int, 6> d) { 
  rep(i, 6) if(c[i] != d[i]) {
    if(c[i] > d[i]) return 1;
    else return -1;
  }
  return 0;
} // bigger = 1, equal = 0, smaller = -1

void donothing(){
// a<int, 6> check(C c, v<C> w) {
//   w.pb(c);
//   bool isflush = 0, isstraight = 0;
//   sor(w, colorc);
//   if(w[0].snd == w[4].snd) isflush = 1;
//   v<I> b;
//   each(x, w) b.pb(x.fst);
//   sor(b, greater<int>());
//   { // straight
//     set<int> st;
//     each(x, b) st.is(x);
//     bool iss = 1;
//     if(sz(st) == 5) {
//       if(b[4] == 1) {
//         if(b[0] == 5) {
//           rep(i, 3) if(b[i] - b[i + 1] != 1) {iss = 0; break;}
//           if((b[3] != 2)) {iss = 0;}
//         } elif (b[0] == 13) {
//           rep(i, 3) if(b[i] - b[i + 1] != 1) {iss = 0; break;}
//           if((b[3] != 10)) {iss = 0;}
//         }
//       } else {
//         rep(i, 4) if(b[i] - b[i + 1] != 1) {iss = 0; break;}
//       }
//       if(iss) isstraight = 1;
//     }
//   }
//   if(isflush && isstraight) {
//     if(b[4] == 1) return {9, 5, 0, 0, 0, 0};
//     else return {9, b[0], 0, 0, 0, 0};
//   }
//   map<int, int> cnt;
//   each(x, b) cnt[x] ++;
//   bool isfour = 0;
//   each(x, y, cnt) if(y == 4) {
//     isfour = 1;
//   }
//   if(isfour) {
//     int aa, bb;
//     each(x, y, cnt) {if(y == 4) aa = x; else bb = x;}
//     if(aa == 1) aa = 14; if(bb == 1) bb = 14;
//     return {8, aa, bb, 0, 0, 0};
//   }
//   bool th = 0, tw = 0;
//   {
//     each(_, y, cnt) {
//       if(y == 3) th = 1;
//       if(y == 2) tw = 1;
//     }
//     if(th && tw) {
//       int aa, bb;
//       each(x, y, cnt) {if(y == 3) aa = x; elif(y == 2) bb = x;}
//       if(aa == 1) aa = 14; if(bb == 1) bb = 14;
//       return {7, aa, bb, 0, 0, 0};
//     }
//     if(isflush) {
//       if(b[4] == 1) return {6, 14, b[0], b[1], b[2], b[3]};
//       else return {6, b[0], b[1], b[2], b[3], b[4]};
//     }
//     if(isstraight) {
//       if(b[4] == 1) return {5, 5, 0, 0, 0, 0};
//       else return {5, b[0], 0, 0, 0, 0};
//     }
//   }
//   v<I> d;
//   each(x, b) {
//     if(x == 1) d.pb(14);
//     else d.pb(x);
//   }
//   sor(d, greater<int>());
//   map<int, int> nt;
//   each(x, d) nt[x] ++;
//   if(th) {
//     int aa, bb = 0, cc;
//     each(x, y, nt) {
//       if(y == 3) aa = x;
//       elif(bb == 0) bb = x;
//       else cc = x;
//       if(cc > bb) swap(bb, cc);
//     }
//     return {4, aa, bb, cc, 0, 0}; 
//   }
//   int tww = 0;
//   each(_, y, nt) if(y == 2) tww ++;
//   if(tww == 2) {
//     int aa = 0, bb, cc;
//     each(x, y, nt) {
//       if(y == 2 && aa == 0) aa = x;
//       elif(y == 2) bb = x;
//       else cc = x;
//     }
//     if(bb > aa) swap(aa, bb);
//     return {3, aa, bb, cc, 0, 0};
//   }
//   if(tw == 1) {
//     int aa;
//     v<int> anss;
//     each(x, y, nt) {
//       if(y == 2) aa = x;
//       else anss.pb(x);
//     }
//     sor(anss, greater<int>());
//     // assert(sz(anss) != 3);
//     return {2, aa, anss[0], anss[1], anss[2], 0};
//   }
//   //high
//   a<int, 6> anss; anss[0] = 1;
//   rep(i, 1, 6) anss[i] = d[i - 1];
//   return anss;
// }
}

a<int, 6> check(C c, v<C> w) {
  w.pb(c);
  v<int> r;
  each(x, w) {
    if(x.fst == 1) r.pb(14);
    else r.pb(x.fst);
  }
  sor(r, greater<>());
  bool isflush = 1;
  rep(i, 1, 5) if(w[i].snd != w[0].snd) isflush = 0;

  bool isstraight = 0;
  int straighthigh = 0;

  bool diff1 = 1;
  rep(i, 4) if(r[i] - r[i + 1] != 1) diff1 = 0;
  if(diff1) {
    isstraight = 1;
    straighthigh = r[0];
  } elif(r[0] == 14 && r[1] == 5 && r[2] == 4 && r[3] == 3 && r[4] == 2) {
    isstraight = 1;
    straighthigh = 5;
  }
  int cnt[15]{0}; each(x, r) cnt[x] ++;
  v<pii> t;
  rep(i, 2, 15) if(cnt[i] > 0) t.pb({cnt[i], i});
  sor(t, greater<pii>());

  dbg(t);

  if(isflush && isstraight) 
    return {9, straighthigh, 0, 0, 0, 0};
  if(t[0].fst == 4) 
    return {8, t[0].snd, t[1].snd, 0, 0, 0};
  if(t[0].fst == 3 && t[1].fst == 2)
    return {7, t[0].snd, t[1].snd, 0, 0, 0};
  if(isflush) return {6, r[0], r[1], r[2], r[3], r[4]};
  if(isstraight) return {5, straighthigh, 0, 0, 0, 0};
  if(t[0].fst == 3) 
    return {4, t[0].snd, t[1].snd, t[2].snd, 0, 0};
  if(t[0].fst == 2 && t[1].fst == 2)
    return {3, t[0].snd, t[1].snd, t[2].snd, 0, 0};
  if(t[0].fst == 2) 
    return {2, t[0].snd, t[1].snd, t[2].snd, t[3].snd, 0};
  return {1, r[0], r[1], r[2], r[3], r[4]};
}

v<C> stoC(v<string> s) {
  v<C> ans;
  each(x, s) {
    int n, c;
    if(x[0] >= '2' && x[0] <= '9') n = x[0] - '0';
    else {
      if(x[0] == 'T') n = 10;
      if(x[0] == 'J') n = 11;
      if(x[0] == 'Q') n = 12;
      if(x[0] == 'K') n = 13;
      if(x[0] == 'A') n = 1;
    }
    if(x[1] == 'C') c = 0;
    if(x[1] == 'D') c = 1;
    if(x[1] == 'H') c = 2;
    if(x[1] == 'S') c = 3;
    ans.pb({n, c});
  }
  return ans;
}

auto Mainsol = [](){
  VEC(string, wo, 4);
  VEC(string, fa, 4);
  auto w = stoC(wo), f = stoC(fa);
  set<C> vis;
  each(x, w) vis.is(x);
  each(x, f) vis.is(x);
  dbg(w); dbg(f);

  v<C> deck;
  rep(i, 1, 14) rep(j, 4) {
    if(!vis.count({i, j})) deck.pb({i, j});
  }

  v<a<int, 6>> wocards(sz(deck));
  rep(i, sz(deck)) wocards[i] = check(deck[i], w); 

  bool mywin = 1, fawin = 0;
  rep(i, sz(deck)) {
    C fapai = deck[i];
    auto facards = check(fapai, f);
    a<int, 6> maxwocards = {0, 0, 0, 0, 0, 0};
    rep(j, sz(deck)) {
      if(i == j) continue;
      if(cmpa(wocards[j], maxwocards) == 1) {
        maxwocards = wocards[j];
      }
    }

    int res = cmpa(maxwocards, facards);
    if(res == -1) {
      mywin = 0;
      fawin = 1;
    } elif(res == 0) {
      mywin = 0;
    }
  }

  if(mywin) out("WoYaoYanPai");
  elif(fawin) out("GeiWoCaPiXie");
  else out("PaiMeiYouWenTi");



};

string MAIN = []() {
  Int T__ = 1;
  in(T__); // check it!!!!
  rep(TestCase, T__){dbg(TestCase); Mainsol();}
  return "Fibel";
}();

int32_t main(){return "Sistine", 0;}
//test
/*

*/

//============================================================================//
//==                        SISTINE_FIBEL  システィーナ=フィーベ           ==//
//============================================================================//