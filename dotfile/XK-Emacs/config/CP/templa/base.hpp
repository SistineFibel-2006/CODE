#ifndef CP_TEMPLA_BASE_HPP
#define CP_TEMPLA_BASE_HPP

#include <algorithm>
#include <array>
#include <bitset>
#include <bit>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include "vec.hpp"
using namespace std;

using ll = long long;
using ull = unsigned long long;
using u64 = uint64_t;
using ld = long double;
using i128 = __int128_t;
using u128 = __uint128_t;

constexpr int inf = 1 << 30;
constexpr ll INF = 1LL << 60;
constexpr ll LINF = 0x1fffffffffffffffLL;
constexpr ll MINF = 0x7fffffffffffLL;
constexpr int MOD = 1'000'000'007;
constexpr int MODD = 998'244'353;

template <class A, class B>
bool chmax(A& a, const B& b) { return b > a ? (a = b, true) : false; }
template <class A, class B>
bool chmin(A& a, const B& b) { return b < a ? (a = b, true) : false; }

#define sz(x) ((long long)(x).size())
// rep supports rep(n), rep(i,n), rep(i,l,r), and rep(i,l,r,step).
// 中文：rep 支持 rep(n)、rep(i,n)、rep(i,l,r) 和 rep(i,l,r,step) 四种循环形式。
#define CP_REP1(n) for (ll _ = 0; _ < (n); ++_)
#define CP_REP2(i, n) for (ll i = 0; i < (n); ++i)
#define CP_REP3(i, a, b) for (ll i = (a); i < (b); ++i)
#define CP_REP4(i, a, b, step) for (ll i = (a); i < (b); i += (step))
#define CP_REP_SELECT(_1, _2, _3, _4, NAME, ...) NAME
#define rep(...) CP_REP_SELECT(__VA_ARGS__, CP_REP4, CP_REP3, CP_REP2, CP_REP1)(__VA_ARGS__)
#define Rep(i, a, b) for (ll i = (a); i < (b); ++i)
// rrep supports rrep(n), rrep(i,n), and rrep(i,l,r), over half-open ranges.
// 中文：rrep 支持 rrep(n)、rrep(i,n) 和 rrep(i,l,r)，循环范围按左闭右开处理。
#define CP_RREP1(n) for (ll _ = (n); _-- > 0; )
#define CP_RREP2(i, n) for (ll i = (n); i-- > 0; )
#define CP_RREP3(i, a, b) for (ll i = (b); i-- > (a); )
#define CP_RREP_SELECT(_1, _2, _3, NAME, ...) NAME
#define rrep(...) CP_RREP_SELECT(__VA_ARGS__, CP_RREP3, CP_RREP2, CP_RREP1)(__VA_ARGS__)
// each(range) iterates values; each(key,value,range) destructures pairs.
// 中文：each(range) 遍历元素；each(key,value,range) 可解构遍历键值对。
#define CP_EACH1(i, range) for (auto&& i : range)
#define CP_EACH2(x, y, range) for (auto&& [x, y] : range)
#define CP_EACH3(x, y, z, range) for (auto&& [x, y, z] : range)
#define CP_EACH4(w, x, y, z, range) for (auto&& [w, x, y, z] : range)
#define CP_EACH_SELECT(_1, _2, _3, _4, _5, NAME, ...) NAME
#define each(...) CP_EACH_SELECT(__VA_ARGS__, CP_EACH4, CP_EACH3, CP_EACH2, CP_EACH1)(__VA_ARGS__)
#define CP_ALL1(c) begin(c), end(c)
#define CP_ALL2(c, n) begin(c), begin(c) + (n)
#define CP_ALL3(c, l, r) begin(c) + (l), begin(c) + (r)
#define CP_ALL_SELECT(_1, _2, _3, NAME, ...) NAME
#define all(...) CP_ALL_SELECT(__VA_ARGS__, CP_ALL3, CP_ALL2, CP_ALL1)(__VA_ARGS__)
#define CP_RALL1(c) rbegin(c), rend(c)
#define CP_RALL2(c, n) rbegin(c), rbegin(c) + (n)
#define CP_RALL3(c, l, r) rbegin(c) + (l), rbegin(c) + (r)
#define rall(...) CP_ALL_SELECT(__VA_ARGS__, CP_RALL3, CP_RALL2, CP_RALL1)(__VA_ARGS__)
/// @brief ll sum of a container, prefix [0,n), or range [l,r); avoids member-name macro collisions.
/// 中文：以 ll 累加整个容器、前缀 [0,n) 或区间 [l,r)，避免宏破坏 BIT::sum 等成员名。
template<class Range> ll sum(const Range& values) { return accumulate(begin(values), end(values), 0LL); }
template<class Range> ll sum(const Range& values, ll n) { return accumulate(begin(values), begin(values)+n, 0LL); }
template<class Range> ll sum(const Range& values, ll l, ll r) { return accumulate(begin(values)+l, begin(values)+r, 0LL); }
#define dsum(...) accumulate(all(__VA_ARGS__), 0.0L)
#define Msum(...) accumulate(all(__VA_ARGS__), mint{})
#define elif else if
#define fst first
#define snd second
#define pb push_back
#define em emplace_back
#define is insert
#define el '\n'

template<class T> using V = vec<T>;
template<class T, size_t N> using AR = array<T, N>;
template<class T> using v = vector<T>;
template<class T, size_t N> using a = array<T, N>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<ld, ld>;
template<class T> using pq = priority_queue<T, vector<T>, greater<T>>;

namespace cp_detail {
template<class T, class = void> struct is_iterable : false_type {};
template<class T> struct is_iterable<T, void_t<decltype(begin(declval<const T&>())),
                                                decltype(end(declval<const T&>()))>> : true_type {};
template<class T, class = void> struct is_tuple_like : false_type {};
template<class T> struct is_tuple_like<T, void_t<decltype(tuple_size<decay_t<T>>::value)>> : true_type {};
template<class T> struct is_pair : false_type {};
template<class A, class B> struct is_pair<pair<A, B>> : true_type {};
template<class T, class = void> struct is_input_streamable : false_type {};
template<class T> struct is_input_streamable<T, void_t<decltype(declval<istream&>() >> declval<T&>())>> : true_type {};

template<class T, enable_if_t<!is_iterable<T>::value && !is_pair<T>::value && !is_tuple_like<T>::value, int> = 0>
void print_debug(const T& x) { cerr << x; }
inline void print_debug(const string& x) { cerr << '"' << x << '"'; }
inline void print_debug(const char* x) { cerr << '"' << x << '"'; }
inline void print_debug(char x) { cerr << '\'' << x << '\''; }
inline void print_debug(bool x) { cerr << (x ? "true" : "false"); }
template<class A, class B> void print_debug(const pair<A, B>& p) {
  cerr << '('; print_debug(p.first); cerr << ", "; print_debug(p.second); cerr << ')';
}
template<class T, enable_if_t<is_tuple_like<T>::value && !is_pair<T>::value, int> = 0>
void print_debug(const T& value);
template<class T, enable_if_t<is_iterable<T>::value && !is_tuple_like<T>::value, int> = 0>
void print_debug(const T& xs) {
  cerr << '['; bool first = true;
  for (const auto& x : xs) { if (!first) cerr << ", "; first = false; print_debug(x); }
  cerr << ']';
}
template<class T, size_t... I>
void print_debug_tuple(const T& value, index_sequence<I...>) {
  cerr << '(';
  bool first = true;
  ((first ? (first = false, void()) : (cerr << ", ", void()),
    print_debug(get<I>(value))), ...);
  cerr << ')';
}
template<class T, enable_if_t<is_tuple_like<T>::value && !is_pair<T>::value, int>>
void print_debug(const T& value) {
  print_debug_tuple(value, make_index_sequence<tuple_size<decay_t<T>>::value>{});
}

/** @brief Recursively reads scalars, pairs, tuples, arrays, and nested containers.
 * 中文：递归读取标量、pair、tuple、数组和嵌套容器。 */
template<class T> void read_one(T& value) {
  using U = decay_t<T>;
  if constexpr (is_same_v<U, string> || is_input_streamable<T>::value) {
    cin >> value;
  } else if constexpr (is_same_v<U, vector<bool>>) {
    for (auto&& bit : value) { bool x; read_one(x); bit = x; }
  } else if constexpr (is_pair<U>::value) {
    read_one(value.first); read_one(value.second);
  } else if constexpr (is_tuple_like<U>::value) {
    apply([](auto&... xs) { (read_one(xs), ...); }, value);
  } else if constexpr (is_iterable<U>::value) {
    for (auto&& item : value) read_one(item);
  } else {
    static_assert(is_input_streamable<T>::value, "type cannot be read by rd/in");
  }
}

/** @brief Recursively prints scalars, pairs, tuples, and containers separated by spaces.
 * 中文：递归输出标量、pair、tuple 和容器，各元素以空格分隔。 */
template<class T> void write_one(const T& value);
template<class T, size_t... I>
void write_tuple(const T& value, index_sequence<I...>) {
  bool first = true;
  ((first ? (first = false, void()) : (cout << ' ', void()),
    write_one(get<I>(value))), ...);
}
template<class T> void write_one(const T& value) {
  using U = decay_t<T>;
  if constexpr (is_same_v<U, string>) {
    cout << value;
  } else if constexpr (is_tuple_like<U>::value) {
    write_tuple(value, make_index_sequence<tuple_size<U>::value>{});
  } else if constexpr (is_iterable<U>::value && !is_same_v<U, string>) {
    bool first = true;
    for (const auto& item : value) {
      if (!first) cout << ' ';
      first = false;
      write_one(item);
    }
  } else {
    cout << value;
  }
}
template<class... Ts> void debug_values(const char* names, const Ts&... xs) {
  cerr << "\033[33m[debug] " << names << " = ";
  bool first = true;
  ((first ? (first = false, void()) : (cerr << " | ", void()), print_debug(xs)), ...);
  cerr << "\033[0m\n";
}
}

#ifdef DEBUG
#define debug(...) do { cp_detail::debug_values(#__VA_ARGS__, __VA_ARGS__); } while (0)
#else
#define debug(...) ((void)0)
#endif
#define dbg(...) debug(__VA_ARGS__)
#define as(...) assert(__VA_ARGS__)

/// @brief Defines yes/no output helpers named after the two arguments.
/// 中文：定义以两个参数命名的 yes/no 输出函数。
#define YESNO(yes_name, no_name) \
  inline void yes_name(bool value = true) { out(value ? #yes_name : #no_name); } \
  inline void no_name() { out(#no_name); }

/** @brief Reads one or more values; vectors, arrays, pairs, and tuples recurse elementwise.
 * 中文：读取一个或多个值；vector、数组、pair 和 tuple 会递归读取各元素。 */
template<class... Ts> void rd(Ts&... xs) { (cp_detail::read_one(xs), ...); }
/// @brief Alias for rd, matching the compact input style used by contest templates.
/// 中文：rd 的别名，采用竞赛模板常用的简短输入写法。
template<class... Ts> void in(Ts&... xs) { rd(xs...); }
template<class... Ts> void wt(const Ts&... xs) {
  bool first = true;
  ((first ? (first = false, void()) : (cout << ' ', void()), cp_detail::write_one(xs)), ...);
  cout << '\n';
}
/// @brief Alias for wt: prints values separated by spaces and appends a newline.
/// 中文：wt 的别名：各值以空格分隔，并在末尾换行。
template<class... Ts> void out(const Ts&... xs) { wt(xs...); }

YESNO(first, second)
YESNO(First, Second)
YESNO(Yes, No)
YESNO(YES, NO)
YESNO(possible, impossible)
YESNO(Possible, Impossible)
YESNO(POSSIBLE, IMPOSSIBLE)

// Declare scalar variables and read them in one statement.
// 中文：在一条语句中声明标量变量并读入。
#define INT(...) int __VA_ARGS__; rd(__VA_ARGS__)
#define LL(...) ll __VA_ARGS__; rd(__VA_ARGS__)
#define ULL(...) ull __VA_ARGS__; rd(__VA_ARGS__)
#define STR(...) string __VA_ARGS__; rd(__VA_ARGS__)
#define CHR(...) char __VA_ARGS__; rd(__VA_ARGS__)
#define DBL(...) double __VA_ARGS__; rd(__VA_ARGS__)
#define LD(...) ld __VA_ARGS__; rd(__VA_ARGS__)
/// @brief Declares a vector initialized with constructor arguments; does not read input.
/// 中文：声明并按构造参数初始化 vector；不会读取输入。
#define vec(type, name, ...) vector<type> name(__VA_ARGS__)
/// @brief Declares a fixed-size array value-initialized to zero/default values.
/// 中文：声明固定长度数组，并用零值/默认值初始化。
#define arr(type, name, size) array<type, size> name{}
/// @brief Declares an n-element vector and reads every element from input.
/// 中文：声明含 n 个元素的 vector，并读取所有元素。
#define VEC(type, name, n) vec<type> name(n); rd(name)
/// @brief Declares a fixed-size array and recursively reads its elements.
/// 中文：声明固定长度数组，并递归读取其中元素。
#define ARR(type, name, n) array<type, n> name{}; rd(name)
/// @brief Declares a 2D vector initialized with the given fill value; does not read input.
/// 中文：声明并按给定填充值初始化二维 vector；不会读取输入。
#define vv(type, name, h, ...) vec<vec<type>> name(h, vec<type>(__VA_ARGS__))
#define vvv(type, name, h, w, ...) vec<vec<vec<type>>> name(h, vec<vec<type>>(w, vec<type>(__VA_ARGS__)))
/// @brief Declares an h-by-w 2D vec and recursively reads every element.
/// 中文：声明 h×w 二维 vec，并递归读取所有元素。
#define VV(type, name, h, w) vec<vec<type>> name(h, vec<type>(w)); rd(name)
/// @brief Declares an h-by-w-by-d 3D vec and recursively reads every element.
/// 中文：声明 h×w×d 三维 vec，并递归读取所有元素。
#define VVV(type, name, h, w, d) vec<vec<vec<type>>> name(h, vec<vec<type>>(w, vec<type>(d))); rd(name)

constexpr ll debug_const(ll judge_value, ll debug_value) {
#ifdef DEBUG
  return debug_value;
#else
  return judge_value;
#endif
}

#endif  // CP_TEMPLA_BASE_HPP
