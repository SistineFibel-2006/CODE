// ---- begin /Users/sistine/Desktop/CODE/yukicoder/1561.cpp ----
// ---- begin templa/base.hpp ----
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
// ---- begin templa/vec.hpp ----

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

template<class Elem> struct vec;

/**
 * @brief A mutable iterator range with common sequence algorithms.
 * 中文：可变迭代器区间，提供常见序列操作。
 * @details Obtain a view with v(), v(l,r), or v(i); indices and ranges are zero-based and half-open.
 * 中文：使用 v()、v(l,r) 或 v(i) 获取视图；下标从 0 开始，区间为左闭右开。
 */
template<class Iter>
struct seq_view {
    using Ref = typename std::iterator_traits<Iter>::reference;
    using Elem = typename std::iterator_traits<Iter>::value_type;

    Iter a, b;

    Iter begin() const { return a; }
    Iter end() const { return b; }
    int size() const { return static_cast<int>(b - a); }

    seq_view(Iter first, Iter last) : a(first), b(last) {}

    seq_view sort() const {
        std::sort(a, b);
        return *this;
    }

    template<class Compare>
    seq_view sort(Compare compare) const {
        std::sort(a, b, compare);
        return *this;
    }

    decltype(auto) operator[](int index) const { return *(a + index); }

    template<class Compare = std::less<Elem>, class Result = vec<int>>
    Result sorti(Compare compare = Compare{}) const {
        Result order(size());
        for (int i = 0; i < size(); ++i) order[i] = i;
        order().sort([&](int lhs, int rhs) { return compare(a[lhs], a[rhs]); });
        return order;
    }

    template<class Result = vec<Elem>>
    Result col() const {
        return Result(begin(), end());
    }

    template<class Equal = std::equal_to<Elem>, class Result = vec<std::pair<Elem, int>>>
    Result rle(Equal equal = Equal{}) const {
        Result result;
        for (const auto& value : *this) {
            if (result.empty() || !equal(result.back().first, value)) result.emp(value, 1);
            else ++result.back().second;
        }
        return result;
    }

    Iter uni() const { return std::unique(a, b); }
    Iter lb(const Elem& value) const { return std::lower_bound(a, b, value); }
    Iter ub(const Elem& value) const { return std::upper_bound(a, b, value); }
    int lbi(const Elem& value) const { return static_cast<int>(lb(value) - a); }
    int ubi(const Elem& value) const { return static_cast<int>(ub(value) - a); }
    seq_view bound(const Elem& left, const Elem& right) const { return {lb(left), lb(right)}; }

    template<class Compare>
    Iter lb(const Elem& value, Compare compare) const {
        return std::lower_bound(a, b, value, compare);
    }

    template<class Compare>
    Iter ub(const Elem& value, Compare compare) const {
        return std::upper_bound(a, b, value, compare);
    }

    template<class Predicate>
    Iter when_true_to_false(Predicate predicate) const {
        if (a == b) return a;
        return std::lower_bound(a, b, *a,
            [&](const Elem& value, const Elem&) { return predicate(value); });
    }

    seq_view same(const Elem& value) const { return {lb(value), ub(value)}; }

    template<class Function>
    auto map(Function function) const {
        using ResultElem = std::decay_t<std::invoke_result_t<Function, Ref>>;
        vec<ResultElem> result;
        for (const auto& value : *this) result.emp(function(value));
        return result;
    }

    Iter max() const { return std::max_element(a, b); }
    Iter min() const { return std::min_element(a, b); }

    template<class Compare>
    Iter min(Compare compare) const { return std::min_element(a, b, compare); }

    seq_view rev() const {
        std::reverse(a, b);
        return *this;
    }
};

/**
 * @brief Vector wrapper with chainable insertion and iterator-range helpers.
 * 中文：支持链式插入和迭代器区间操作的 vector 封装。
 * @details v() returns a mutable view; v(l,r) selects [l,r), and v(i) returns the iterator at index i.
 * 中文：v() 返回可变视图；v(l,r) 选取 [l,r)；v(i) 返回下标 i 对应的迭代器。
 */
template<class Elem>
struct vec {
    using Base = std::vector<Elem>;
    using size_type = typename Base::size_type;
    using Iter = typename Base::iterator;
    using CIter = typename Base::const_iterator;
    using Reference = typename Base::reference;
    using ConstReference = typename Base::const_reference;
    using View = seq_view<Iter>;
    using CView = seq_view<CIter>;

    vec() = default;
    explicit vec(int count, const Elem& value = Elem())
        : a(count > 0 ? static_cast<size_type>(count) : 0, value) {}

    template<class InputIter>
    vec(InputIter first, InputIter last) : a(first, last) {}

    vec(std::initializer_list<Elem> values) : a(std::move(values)) {}
    vec(Base values) : a(std::move(values)) {}

    /// @brief Borrow the underlying vector without copying; mutations affect this vec.
    /// 中文：零拷贝访问底层 vector，修改会同步作用于当前 vec。
    Base& as_vector() & { return a; }
    /// @brief Borrow the underlying vector read-only, without copying.
    /// 中文：零拷贝、只读访问底层 vector。
    const Base& as_vector() const & { return a; }
    /// @brief Move the vector out of an rvalue; the source remains valid but unspecified.
    /// 中文：从右值移出底层 vector；原对象仍有效，但内容未指定。
    Base as_vector() && { return std::move(a); }
    /// @brief Copy a const rvalue into an owning vector, avoiding a dangling reference.
    /// 中文：常量右值复制为独立 vector，避免返回悬空引用。
    Base as_vector() const && { return a; }

    /** @brief Convert an lvalue to vector<Elem>& without copying.
     * 中文：将左值零拷贝转换为 vector<Elem>&。
     * @details static_cast<vector<T>&>(v) mutates v; static_cast<vector<T>>(v) copies.
     * 中文：static_cast<vector<T>&>(v) 可原地修改 v；static_cast<vector<T>>(v) 创建副本。
     * Function template deduction does not use conversions; pass v.as_vector() instead.
     * 中文：函数模板参数推导不会使用转换运算符；此时请传入 v.as_vector()。 */
    operator Base&() & { return a; }
    /// @brief Read-only vector reference conversion. / 转换为只读 vector 引用。
    operator const Base&() const & { return a; }
    /// @brief Move-convert an rvalue to an owning vector. / 将右值移动转换为独立 vector。
    operator Base() && { return std::move(a); }
    /// @brief Copy-convert a const rvalue to an owning vector. / 将常量右值复制转换为独立 vector。
    operator Base() const && { return a; }

    Iter begin() { return a.begin(); }
    CIter begin() const { return a.begin(); }
    CIter cbegin() const { return a.cbegin(); }
    Iter end() { return a.end(); }
    CIter end() const { return a.end(); }
    CIter cend() const { return a.cend(); }
    int size() const { return static_cast<int>(a.size()); }
    bool empty() const { return a.empty(); }

    Reference back() { return a.back(); }
    ConstReference back() const { return a.back(); }

    vec sortunied() const {
        vec result = *this;
        result().sort();
        result.a.erase(result().uni(), result.end());
        return result;
    }

    Iter operator()(int index) { return a.begin() + index; }
    CIter operator()(int index) const { return a.begin() + index; }
    View operator()(int left, int right) { return {(*this)(left), (*this)(right)}; }
    CView operator()(int left, int right) const { return {(*this)(left), (*this)(right)}; }
    View operator()() { return (*this)(0, size()); }
    CView operator()() const { return (*this)(0, size()); }

    Reference operator[](int index) { return a[index]; }
    ConstReference operator[](int index) const { return a[index]; }
    Base& operator*() { return a; }
    const Base& operator*() const { return a; }

    void reserve(size_type count) { a.reserve(count); }
    void resize(size_type count) { a.resize(count); }
    void resize(size_type count, const Elem& value) { a.resize(count, value); }
    void clear() { a.clear(); }
    void assign(size_type count, const Elem& value) { a.assign(count, value); }

    template<class InputIter>
    void assign(InputIter first, InputIter last) { a.assign(first, last); }

    Iter erase(Iter position) { return a.erase(position); }
    Iter erase(Iter first, Iter last) { return a.erase(first, last); }

    vec& push(Elem value) {
        a.push_back(std::move(value));
        return *this;
    }

    template<class... Args>
    vec& emp(Args&&... args) {
        a.emplace_back(std::forward<Args>(args)...);
        return *this;
    }

    template<class Range>
    vec& app(const Range& values) {
        for (const auto& value : values) a.push_back(value);
        return *this;
    }

    Elem pop() {
        Elem value = std::move(a.back());
        a.pop_back();
        return value;
    }

    bool operator==(const vec& other) const { return a == other.a; }
    bool operator!=(const vec& other) const { return a != other.a; }
    bool operator<(const vec& other) const { return a < other.a; }
    bool operator<=(const vec& other) const { return a <= other.a; }
    bool operator>(const vec& other) const { return a > other.a; }
    bool operator>=(const vec& other) const { return a >= other.a; }

    vec<vec<Elem>> pile(int count) const { return vec<vec<Elem>>(count, *this); }

    template<class Predicate>
    vec& filter(Predicate predicate) {
        size_type write = 0;
        for (size_type read = 0; read < a.size(); ++read) {
            if (predicate(a[read])) std::swap(a[write++], a[read]);
        }
        a.resize(write);
        return *this;
    }

private:
    Base a;
};

template<class Stream, class A, class B>
Stream& operator>>(Stream& input, vec<std::pair<A, B>>& values) {
    for (auto& value : values) input >> value.first >> value.second;
    return input;
}

template<class Stream, class T>
Stream& operator>>(Stream& input, vec<T>& values) {
    for (auto& value : values) input >> value;
    return input;
}

template<class Stream, class T>
Stream& operator<<(Stream& output, const vec<T>& values) {
    for (int i = 0; i < values.size(); ++i) {
        if (i) output << ' ';
        output << values[i];
    }
    return output;
}

template<class Stream, class A, class B>
Stream& operator<<(Stream& output, const vec<std::pair<A, B>>& values) {
    for (int i = 0; i < values.size(); ++i) {
        if (i) output << ' ';
        output << '(' << values[i].first << ',' << values[i].second << ')';
    }
    return output;
}

// ---- end templa/vec.hpp ----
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

// ---- end templa/base.hpp ----
// ---- begin templa/common.hpp ----

/**
 * @file common.hpp
 * @brief Common precomputation and search helpers.
 * 中文：常用预处理与搜索工具。
 * @details Include with #include "templa/common.hpp". Names are placed in
 * 中文：通过 #include "templa/common.hpp" 引入；函数放在
 * namespace xk to avoid collisions with standard-library algorithms.
 * 中文：cp 命名空间中，以避免与标准库算法重名。
 */
namespace xk {

/**
 * @brief Finds the last/first boundary of a monotone predicate on integers.
 * 中文：在整数范围内二分查找单调谓词的边界。
 * @param check Predicate that is true at ok and false at ng.
 * 中文：谓词 check 在 ok 处为真，在 ng 处为假。
 * @param ok Known true endpoint; @param ng known false endpoint.
 * 中文：ok 是已知为真的端点；ng 是已知为假的端点。
 * @details Returns ok when endpoints are adjacent. The endpoint order may be
 * 中文：当两端点相邻时返回 ok；端点顺序可以
 * increasing or decreasing. Set check_ok=false to skip the debug assertion.
 * 中文：递增或递减。设置 check_ok=false 可跳过调试断言。
 */
template<class Check>
ll binary_search(Check check, ll ok, ll ng, bool check_ok = true) {
    if (check_ok) assert(check(ok) && !check(ng));
    while ((i128)ok - ng > 1 || (i128)ng - ok > 1) {
        ll mid = std::midpoint(ok, ng);
        (check(mid) ? ok : ng) = mid;
    }
    return ok;
}

/**
 * @brief Binary search on a monotone predicate over real numbers.
 * 中文：在实数范围内对单调谓词执行二分搜索。
 * @param check Predicate true at ok and false at ng.
 * 中文：谓词 check 在 ok 处为真，在 ng 处为假。
 * @param iterations Number of bisection steps; defaults to 100.
 * 中文：二分迭代次数，默认 100 次。
 */
template<class Check>
double binary_search_real(Check check, double ok, double ng, int iterations = 100) {
    assert(check(ok) && !check(ng));
    while (iterations--) {
        double mid = std::midpoint(ok, ng);
        (check(mid) ? ok : ng) = mid;
    }
    return std::midpoint(ok, ng);
}

/**
 * @brief Returns the insertion index from lower_bound on a sorted range.
 * 中文：在已排序区间上执行 lower_bound，并返回插入位置的下标。
 * @details LB(v, x) is equivalent to lower_bound(begin(v), end(v), x) - begin(v).
 * 中文：LB(v, x) 等价于 lower_bound(begin(v), end(v), x) - begin(v)。
 */
template<class Range, class T, class Compare = less<>>
ll LB(const Range& values, const T& target, Compare compare = Compare{}) {
    return lower_bound(begin(values), end(values), target, compare) - begin(values);
}

/**
 * @brief Returns the insertion index from upper_bound on a sorted range.
 * 中文：在已排序区间上执行 upper_bound，并返回插入位置的下标。
 * @details UB(v, x) is equivalent to upper_bound(begin(v), end(v), x) - begin(v).
 * 中文：UB(v, x) 等价于 upper_bound(begin(v), end(v), x) - begin(v)。
 */
template<class Range, class T, class Compare = less<>>
ll UB(const Range& values, const T& target, Compare compare = Compare{}) {
    return upper_bound(begin(values), end(values), target, compare) - begin(values);
}

/**
 * @brief Builds prefix sums from a range.
 * 中文：根据一个区间构造前缀和。
 * @param leading_zero If true, result has n+1 elements and result[0] is zero.
 * 中文：为 true 时，结果长度为 n+1，且 result[0] 为零。
 * If false, result[i] is the inclusive prefix through input[i].
 * 中文：为 false 时，result[i] 是截至 input[i]（含该项）的前缀和。
 */
template<class Range>
auto cumsum(const Range& values, bool leading_zero = true) {
    using T = decay_t<decltype(*begin(values))>;
    vector<T> prefix;
    if (leading_zero) prefix.emplace_back(T{});
    for (const auto& value : values) {
        prefix.push_back((prefix.empty() ? T{} : prefix.back()) + value);
    }
    return prefix;
}

/** @brief Sorts a vector and removes duplicate values.
 * 中文：对 vector 排序并删除重复值。 */
template<class T, class Compare = less<>>
void sort_unique(vector<T>& values, Compare compare = Compare{}) {
    sort(values.begin(), values.end(), compare);
    values.erase(unique(values.begin(), values.end()), values.end());
}

/**
 * @brief Run-length encodes consecutive equal values.
 * 中文：对连续相同的值进行游程编码。
 * @return Pairs of {value, run length}, preserving input order.
 * 中文：返回 {值, 连续长度}，并保持原有顺序。
 */
template<class Range>
auto run_length_encode(const Range& values) {
    using T = decay_t<decltype(*begin(values))>;
    vector<pair<T, ll>> result;
    for (const auto& value : values) {
        if (result.empty() || result.back().first != value) result.emplace_back(value, 1);
        else ++result.back().second;
    }
    return result;
}

/**
 * @brief Coordinate-compresses values.
 * 中文：对数值进行坐标压缩。
 * @return {sorted unique values, rank for each input element}.
 * 中文：返回 {排序去重后的值, 每个输入元素对应的排名}。
 */
template<class Range>
auto coordinate_compress(const Range& input) {
    using T = decay_t<decltype(*begin(input))>;
    vector<T> values(begin(input), end(input));
    sort_unique(values);
    vector<ll> rank;
    rank.reserve(values.size());
    for (const auto& x : input)
        rank.push_back(lower_bound(values.begin(), values.end(), x) - values.begin());
    return pair<vector<T>, vector<ll>>(move(values), move(rank));
}

/** @brief Counts values equal to target in a range.
 * 中文：统计区间中等于 target 的元素个数。 */
template<class Range, class Value>
ll count_value(const Range& values, const Value& target) {
    return count(begin(values), end(values), target);
}

/** @brief Counts elements satisfying predicate.
 * 中文：统计满足 predicate 的元素个数。 */
template<class Range, class Predicate>
ll count_if_value(const Range& values, Predicate predicate) {
    return count_if(begin(values), end(values), move(predicate));
}

/** @brief Erases all elements satisfying predicate from a sequence container.
 * 中文：从序列容器中删除所有满足 predicate 的元素。 */
template<class Sequence, class Predicate>
void filter_inplace(Sequence& values, Predicate predicate) {
    values.erase(remove_if(values.begin(), values.end(), move(predicate)), values.end());
}

/** @brief Creates [first, first+n) as a vector of long long values.
 * 中文：创建内容为 [first, first+n) 的 long long 向量。 */
inline vector<ll> iota_vector(ll n, ll first = 0) {
    vector<ll> values(n);
    iota(values.begin(), values.end(), first);
    return values;
}

/** @brief Removes and returns the first value of a deque. Requires nonempty input.
 * 中文：移除并返回 deque 的首元素；容器必须非空。 */
template<class T>
T pop(deque<T>& values) {
    T result = move(values.front());
    values.pop_front();
    return result;
}

/** @brief Removes and returns the top value of a priority queue. Requires nonempty input.
 * 中文：移除并返回优先队列的队首元素；容器必须非空。 */
template<class T, class Container, class Compare>
T pop(priority_queue<T, Container, Compare>& values) {
    T result = values.top();
    values.pop();
    return result;
}

/** @brief Removes and returns the last value of a vector. Requires nonempty input.
 * 中文：移除并返回 vector 的末尾元素；容器必须非空。 */
template<class T>
T pop(vector<T>& values) {
    T result = move(values.back());
    values.pop_back();
    return result;
}

/** @brief Removes and returns the top value of a stack. Requires nonempty input.
 * 中文：移除并返回栈顶元素；容器必须非空。 */
template<class T>
T pop(stack<T>& values) {
    T result = values.top();
    values.pop();
    return result;
}

/** @brief Returns floor(a/b), rounding toward negative infinity; requires b != 0.
 * 中文：返回 floor(a/b)，即向负无穷方向取整；要求 b != 0。 */
template<class T>
T floor_div(T a, T b) {
    T q = a / b, r = a % b;
    if (r != 0 && ((a < 0) != (b < 0))) --q;
    return q;
}

/** @brief Returns ceil(a/b), rounding toward positive infinity; requires b != 0.
 * 中文：返回 ceil(a/b)，即向正无穷方向取整；要求 b != 0。 */
template<class T>
T ceil_div(T a, T b) {
    T q = a / b, r = a % b;
    if (r != 0 && ((a < 0) == (b < 0))) ++q;
    return q;
}

/** @brief Computes a^exponent modulo mod; requires exponent >= 0 and mod > 0.
 * 中文：计算 a^exponent mod mod；要求 exponent >= 0 且 mod > 0。 */
inline ll mod_pow(ll a, ll exponent, ll mod) {
    assert(mod > 0 && exponent >= 0);
    a %= mod;
    if (a < 0) a += mod;
    ll result = 1 % mod;
    while (exponent > 0) {
        if (exponent & 1) result = (i128)result * a % mod;
        a = (i128)a * a % mod;
        exponent >>= 1;
    }
    return result;
}

/** @brief Returns prime factors as {prime, exponent}; n must be positive.
 * 中文：返回格式为 {质因数, 指数} 的分解结果；n 必须为正数。 */
inline vector<pair<ll, ll>> factorize(ll n) {
    assert(n > 0);
    vector<pair<ll, ll>> factors;
    for (ll p = 2; p <= n / p; ++p) {
        if (n % p != 0) continue;
        ll exponent = 0;
        do { n /= p; ++exponent; } while (n % p == 0);
        factors.emplace_back(p, exponent);
    }
    if (n > 1) factors.emplace_back(n, 1);
    return factors;
}

/** @brief Returns all positive divisors of n in increasing order; n must be positive.
 * 中文：按升序返回 n 的所有正因数；n 必须为正数。 */
inline vector<ll> divisors(ll n) {
    assert(n > 0);
    vector<ll> result;
    for (ll d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        result.push_back(d);
        if (d != n / d) result.push_back(n / d);
    }
    sort(result.begin(), result.end());
    return result;
}

/** @brief Returns a boolean sieve where result[x] indicates whether x is prime.
 * 中文：返回布尔筛，result[x] 表示 x 是否为质数。 */
inline vector<bool> prime_sieve(int n) {
    assert(n >= 0);
    vector<bool> prime(n + 1, true);
    if (n >= 0) prime[0] = false;
    if (n >= 1) prime[1] = false;
    for (ll p = 2; p <= n / p; ++p)
        if (prime[p]) for (ll x = p * p; x <= n; x += p) prime[x] = false;
    return prime;
}

}  // namespace xk

// ---- end templa/common.hpp ----
// ---- begin templa/math/BerlekampMassey.hpp ----

namespace xk {
/** @brief Finds the shortest linear recurrence fitting a sequence over a field, O(n^2).
 * 中文：在域上求拟合给定数列的最短线性递推，复杂度 O(n^2)。
 * @details Use a prime-modulus modint. Returns c with a[i]=sum(c[j]*a[i-1-j]).
 * 中文：建议使用质数模数的 modint；返回 c，满足 a[i]=sum(c[j]*a[i-1-j])。
 * The result fits the supplied prefix; extrapolation requires a valid recurrence assumption.
 * 中文：结果保证拟合给定前缀；外推后续项需要数列确实满足该递推的依据。
 * Empty/all-zero input returns an empty recurrence. Division by nonzero values must be exact.
 * 中文：空序列或全零序列返回空递推；类型必须支持非零元素的精确除法。 */
template<class Range>
auto berlekamp_massey(const Range& values) {
    using T = decay_t<decltype(*begin(values))>;
    vector<T> a(begin(values), end(values)), c{T(1)}, b{T(1)};
    // c stores the connection polynomial 1+c[1]x+...; returned recurrence coefficients have opposite signs.
    // 中文：c 存连接多项式 1+c[1]x+...，最终递推系数要取相反数。
    int length = 0, shift = 1;
    T last = T(1);
    for (int i = 0; i < (int)a.size(); ++i) {
        // Discrepancy: actual value minus the current prediction; zero means no repair is needed.
        // 中文：差异量等于实际值减当前预测值；为零则无需修正。
        T delta = a[i];
        for (int j = 1; j <= length; ++j) delta += c[j] * a[i-j];
        if (delta == T(0)) { ++shift; continue; }
        auto previous = c;
        // Shift the saved failed model so its known discrepancy aligns here, then cancel delta.
        // 中文：平移保存的旧模型，让其已知差异与当前项对齐，再按比例消去 delta。
        T scale = delta / last;
        if (c.size() < b.size() + shift) c.resize(b.size() + shift, T(0));
        for (int j = 0; j < (int)b.size(); ++j) c[j+shift] -= scale * b[j];
        // A failure with 2L<=i forces new length i+1-L; save the previous model for later repairs.
        // 中文：2L<=i 时的失配迫使阶数增至 i+1-L，并保存修正前模型供后续使用。
        if (2 * length <= i) {
            length = i + 1 - length;
            b = std::move(previous); last = delta; shift = 1;
        } else ++shift;
    }
    c.resize(length + 1, T(0));
    c.erase(c.begin());
    for (auto& value : c) value = -value;
    return c;
}
} // namespace xk

// ---- end templa/math/BerlekampMassey.hpp ----
// ---- begin templa/math/LinearRecurrence.hpp ----

namespace xk {
/** @brief Computes the zero-based k-th term by polynomial reduction, O(d^2 log(k+1)).
 * 中文：通过多项式约简计算从 0 编号的第 k 项，复杂度 O(d^2 log(k+1))。
 * @details c defines a[n]=c[0]*a[n-1]+...+c[d-1]*a[n-d]; initial must contain at least d terms.
 * 中文：c 定义 a[n]=c[0]*a[n-1]+...+c[d-1]*a[n-d]；initial 至少提供 d 项。
 * Empty c denotes the identically zero sequence. Uses only addition and multiplication.
 * 中文：空 c 表示恒零序列；计算仅需加法和乘法。 */
template<class Initial, class Coefficients>
auto linear_recurrence_kth(const Initial& initial, const Coefficients& coefficients, uint64_t k) {
    using T = decay_t<decltype(*begin(initial))>;
    vector<T> a(begin(initial), end(initial)), c(begin(coefficients), end(coefficients));
    int d = (int)c.size();
    assert(a.size() >= c.size());
    if (!d) return T(0);
    if (k < a.size()) return a[(size_t)k];
    auto multiply = [&](const vector<T>& lhs, const vector<T>& rhs) {
        vector<T> product(2*d-1, T(0));
        for (int i=0; i<d; ++i) for (int j=0; j<d; ++j) product[i+j] += lhs[i]*rhs[j];
        for (int i=2*d-2; i>=d; --i)
            for (int j=1; j<=d; ++j) product[i-j] += product[i]*c[j-1];
        product.resize(d); return product;
    };
    vector<T> result(d, T(0)), power(d, T(0)); result[0] = T(1);
    if (d==1) power[0]=c[0]; else power[1]=T(1);
    while (k) {
        if (k&1) result=multiply(result,power);
        k>>=1;
        if (k) power=multiply(power,power);
    }
    T answer = T(0);
    for (int i=0; i<d; ++i) answer += result[i]*a[i];
    return answer;
}
/** @brief Fits a recurrence with BM and extrapolates its k-th term.
 * 中文：用 BM 拟合递推并外推第 k 项；适用条件同 berlekamp_massey。 */
template<class Range>
auto extrapolate_kth(const Range& prefix, uint64_t k) {
    return linear_recurrence_kth(prefix, berlekamp_massey(prefix), k);
}
} // namespace xk

// ---- end templa/math/LinearRecurrence.hpp ----

// #include "templa/dynamic_modint.hpp"
// typedef mint mm;

// ---- begin templa/math/ModInt.hpp ----
// ---- begin templa/math/NumberTheory.hpp ----
// ---- begin templa/math/MillerRabin.hpp ----

namespace xk::nt {
namespace miller_rabin_detail {
inline u64 mul_mod(u64 a, u64 b, u64 mod) {
    return static_cast<u64>(static_cast<u128>(a) * b % mod);
}
inline u64 power(u64 a, u64 e, u64 mod) {
    u64 result = 1;
    for (; e; e >>= 1, a = mul_mod(a, a, mod))
        if (e & 1) result = mul_mod(result, a, mod);
    return result;
}
inline bool test(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) d >>= 1, ++s;
    // 全部 uint64 范围的确定性底数 / Deterministic bases for the full uint64 range.
    // Source: https://miller-rabin.appspot.com/ (Jim Sinclair, 2011).
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        a %= n;
        if (a == 0) continue;
        u64 x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool passed = false;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { passed = true; break; }
        }
        if (!passed) return false;
    }
    return true;
}
} // namespace miller_rabin_detail

/** @brief 确定性 Miller–Rabin 素性判断 / Deterministic Miller–Rabin primality test.
 * @param n 至多 64 位的整数；负数、0、1 返回 false。
 * Integer of at most 64 bits; negatives, zero and one return false.
 * @return 当且仅当 n 是素数时返回 true / True if and only if n is prime.
 * @details 支持整个 [0, 2^64-1]，使用 u128 精确模乘，无随机误判。
 * Covers [0, 2^64-1] using exact u128 multiplication, with no probabilistic error.
 * 七组底数，O(log n) 次模乘，O(1) 空间 / Seven bases, O(log n) modular products, O(1) space.
 * @code
 * bool ok = xk::nt::is_prime(998244353);
 * bool large = xk::nt::is_prime(18446744073709551557ULL);
 * @endcode
 */
template <class Integer, enable_if_t<is_integral_v<Integer> && (sizeof(Integer) <= 8), int> = 0>
inline bool is_prime(Integer n) {
    if constexpr (is_signed_v<Integer>) if (n < 0) return false;
    return miller_rabin_detail::test(static_cast<u64>(n));
}

/// @brief is_prime 的同义接口，范围与复杂度相同 / Alias of is_prime with the same domain and complexity.
template <class Integer, enable_if_t<is_integral_v<Integer> && (sizeof(Integer) <= 8), int> = 0>
inline bool miller_rabin(Integer n) { return is_prime(n); }
} // namespace xk::nt

// ---- end templa/math/MillerRabin.hpp ----
#include <stdexcept>

namespace xk::nt {
/// @brief Inverse modulo positive m; throws if gcd(a,m)!=1. m=1 returns 0.
/// 中文：求正模数 m 下的逆元；不互质则抛异常，m=1 返回 0。
inline ll inv_mod(ll a,ll m) {
    if(m<=0)throw invalid_argument("modulus must be positive");
    a%=m;if(a<0)a+=m;
    i128 r=m,s=a,x=0,y=1;
    while(s){i128 q=r/s; r-=q*s;swap(r,s);x-=q*y;swap(x,y);}
    if(r!=1)throw domain_error("modular inverse does not exist");
    x%=m;if(x<0)x+=m;return (ll)x;
}
/// @brief a^n mod m, for n>=0 and 1<=m<=LLONG_MAX; widened multiplication.
/// 中文：求 a^n mod m，要求 n>=0、1<=m<=LLONG_MAX，乘法使用 i128。
inline ll pow_mod(ll a,ll n,ll m) {
    if(n<0 || m<=0)throw invalid_argument("invalid modular power");
    a%=m;if(a<0)a+=m;ll result=1%m;
    while(n){if(n&1)result=(ll)((i128)result*a%m);a=(ll)((i128)a*a%m);n>>=1;}
    return result;
}
/** @brief Generalized CRT in O(k log M); {0,0} means inconsistent, empty input gives {0,1}.
 * 中文：广义 CRT，O(k log M)；无解返回 {0,0}，空输入返回 {0,1}。
 * @details Positive moduli required; throws overflow_error if the merged modulus exceeds LLONG_MAX.
 * 中文：模数须为正；合并模数超出 LLONG_MAX 时抛出 overflow_error。 */
inline pair<ll,ll> crt(const vector<ll>& residues,const vector<ll>& moduli) {
    if(residues.size()!=moduli.size())throw invalid_argument("CRT size mismatch");
    ll r=0,period=1;
    for(size_t i=0;i<residues.size();++i){
        ll m=moduli[i];if(m<=0)throw invalid_argument("CRT modulus must be positive");
        ll b=residues[i]%m;if(b<0)b+=m;
        ll g=std::gcd(period,m);i128 delta=(i128)b-r;
        if(delta%g)return {0,0};
        ll q=m/g;
        i128 combined=(i128)period*q;
        if(combined>numeric_limits<ll>::max())throw overflow_error("CRT modulus overflow");
        i128 t=q==1?0:(delta/g%q)*inv_mod(period/g,q)%q;
        i128 value=((i128)r+period*t)%combined;if(value<0)value+=combined;
        r=(ll)value;period=(ll)combined;
    }
    return {r,period};
}
/** @brief Exact sum floor((a*i+b)/m), 0<=i<n, using Euclidean descent, O(log m).
 * 中文：类欧几里得精确计算 0<=i<n 的 floor((a*i+b)/m) 之和，O(log m)。
 * @details 0<=n<2^32, 1<=m<2^32; signed ll a/b. Returns i128 without wrapping.
 * 中文：0<=n<2^32，1<=m<2^32；a/b 为有符号 ll，返回 i128，不回绕。 */
inline i128 floor_sum128(ll n,ll m,ll a,ll b) {
    if(n<0 || (unsigned long long)n>=(1ULL<<32) || m<=0 || (unsigned long long)m>=(1ULL<<32))
        throw invalid_argument("floor_sum domain: n<2^32, 0<m<2^32");
    i128 N=n,M=m,A=a,B=b,answer=0;
    auto floor_div=[](i128 x,i128 y){i128 q=x/y;if(x%y<0)--q;return q;};
    i128 qa=floor_div(A,M),qb=floor_div(B,M);
    answer+=qa*N*(N-1)/2+qb*N;A-=qa*M;B-=qb*M;
    while(true){
        answer+=(A/M)*N*(N-1)/2+(B/M)*N;A%=M;B%=M;
        i128 top=A*N+B;if(top<M)break;
        N=top/M;B=top%M;swap(A,M);
    }
    return answer;
}
/// @brief Checked ll floor sum; use floor_sum128 when the exact answer may exceed ll.
/// 中文：返回 ll 的类欧几里得；结果溢出抛异常，大结果请用 floor_sum128。
inline ll floor_sum(ll n,ll m,ll a,ll b) {
    i128 value=floor_sum128(n,m,a,b);
    if(value<numeric_limits<ll>::min() || value>numeric_limits<ll>::max())throw overflow_error("floor_sum overflow");
    return (ll)value;
}
/** @brief Linear sieve for primes, smallest prime factors, Euler phi and Mobius mu; O(n).
 * 中文：线性筛，同时求质数、最小质因子、欧拉函数 phi 与莫比乌斯函数 mu，O(n)。
 * @details Arrays cover [0,n]. phi[1]=mu[1]=1; index 0 has no arithmetic meaning.
 * 中文：数组覆盖 [0,n]；phi[1]=mu[1]=1，下标 0 不代表数论函数值。 */
struct LinearSieve {
    vector<int> primes, spf, phi, mu;
    explicit LinearSieve(int n) {
        if(n<0)throw invalid_argument("negative sieve limit");
        spf.resize(n+1);phi.resize(n+1);mu.resize(n+1);
        if(n>=1)phi[1]=mu[1]=1;
        for(int i=2;i<=n;++i){
            if(!spf[i]){spf[i]=i;primes.push_back(i);phi[i]=i-1;mu[i]=-1;}
            for(int p:primes){
                if(p>n/i)break;
                int v=i*p;spf[v]=p;
                if(i%p==0){phi[v]=phi[i]*p;mu[v]=0;break;}
                phi[v]=phi[i]*(p-1);mu[v]=-mu[i];
            }
        }
    }
    /// @brief Factors 1<=x<=limit in O(log x), returning {prime, exponent}.
    /// 中文：分解筛范围内的正整数 x，返回 {质因数, 指数}，O(log x)。
    vector<pair<int,int>> factorize(int x) const {
        if(x<1 || x>=(int)spf.size())throw out_of_range("factorize outside sieve");
        vector<pair<int,int>> result;
        while(x>1){int p=spf[x],e=0;do{x/=p;++e;}while(x%p==0);result.emplace_back(p,e);}
        return result;
    }
};
/// @brief Trial division for positive signed 64-bit n, O(sqrt(n)); use a sieve for many small queries.
/// 中文：试除分解正的 64 位有符号整数，O(sqrt(n))；大量小整数查询请使用筛。
inline vector<pair<ll,int>> trial_factorize(ll n) {
    if(n<1)throw invalid_argument("n must be positive");
    vector<pair<ll,int>> result;
    for(ll p=2;p<=n/p;p+=(p==2?1:2))if(n%p==0){
        int e=0;do{n/=p;++e;}while(n%p==0);result.emplace_back(p,e);
    }
    if(n>1)result.emplace_back(n,1);return result;
}
/// @brief Euler phi of a positive integer using trial factorization, O(sqrt(n)).
/// 中文：通过试除分解计算正整数的欧拉函数，O(sqrt(n))。
inline ll euler_phi(ll n) {
    auto factors=trial_factorize(n);ll result=n;
    for(auto [p,e]:factors)result=result/p*(p-1);return result;
}
/// @brief Exponent of prime p in n!; n>=0 and p must be prime.
/// 中文：计算质数 p 在 n! 中的指数；要求 n>=0 且 p 为质数。
inline ll factorial_valuation(ll n,ll p) {
    if(n<0 || p<2)throw invalid_argument("invalid factorial valuation");
    ll result=0;while(n){n/=p;result+=n;}return result;
}
/** @brief Solves a*x=b (mod m); returns {smallest residue, period}, or {0,0} if impossible.
 * 中文：求解 a*x=b (mod m)，返回 {最小非负解, 周期}，无解返回 {0,0}。
 * @details m>0; all solutions are residue+k*period. Products use i128.
 * 中文：要求 m>0；所有解为 residue+k*period，乘法使用 i128。 */
inline pair<ll,ll> linear_congruence(ll a,ll b,ll m) {
    if(m<=0)throw invalid_argument("modulus must be positive");
    a%=m;if(a<0)a+=m;b%=m;if(b<0)b+=m;
    ll d=std::gcd(a,m);if(b%d)return {0,0};
    ll period=m/d;if(period==1)return {0,1};
    return {(ll)((i128)inv_mod(a/d,period)*(b/d)%period),period};
}
/** @brief Divisor zeta transform: result[n]=sum(input[d], d|n), O(N log N).
 * 中文：约数 zeta 变换，result[n]=sum(input[d], d|n)，O(N log N)。
 * @details Index 0 is ignored and copied unchanged. Works with dynamic_modint and composite moduli.
 * 中文：下标 0 不参与运算且保持原值，支持 dynamic_modint 与合数模数。 */
template<class T> vector<T> divisor_zeta(const vector<T>& input) {
    auto result=input;int n=(int)input.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)result[k]+=input[d];return result;
}
/// @brief Inverse divisor transform, O(N log N), without division.
/// 中文：约数 zeta 的逆变换，O(N log N)，不使用除法。
template<class T> vector<T> divisor_mobius(vector<T> values) {
    int n=(int)values.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)values[k]-=values[d];return values;
}
/// @brief Multiples zeta: result[d]=sum(input[k], d|k), O(N log N), ignoring index 0.
/// 中文：倍数 zeta 变换，result[d]=sum(input[k], d|k)，O(N log N)，忽略下标 0。
template<class T> vector<T> multiple_zeta(const vector<T>& input) {
    auto result=input;int n=(int)input.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)result[d]+=input[k];return result;
}
/// @brief Inverse multiples transform, O(N log N), without division.
/// 中文：倍数 zeta 的逆变换，O(N log N)，不使用除法。
template<class T> vector<T> multiple_mobius(vector<T> values) {
    int n=(int)values.size()-1;
    for(int d=n;d>=1;--d)for(ll k=2LL*d;k<=n;k+=d)values[d]-=values[k];return values;
}
} // namespace xk::nt

// ---- end templa/math/NumberTheory.hpp ----

namespace xk {
namespace mod_detail {
template<int M> struct Fixed {
    static_assert(M>=1,"modulus must be positive");
    static constexpr int modulus() {return M;}
};
template<int Id> struct Runtime {
    static inline int current=998244353;
    static int modulus(){return current;}
    static void set(int m){if(m<1)throw invalid_argument("modulus must be positive");current=m;}
};
}
/** @brief Lightweight modular integer; no global aliases or factorial allocation.
 * 中文：轻量模整数，不定义全局 mint/mm，不自动分配阶乘表。
 * @details Use StaticModInt<M> or DynamicModInt<Id>; 1<=mod<=INT_MAX. Division requires coprimality.
 * 中文：使用 StaticModInt<M> 或 DynamicModInt<Id>，模数为正 int，除数必须与模数互质。 */
template<class Policy> class BasicModInt {
    uint32_t value=0;
public:
    BasicModInt()=default;
    template<class T, enable_if_t<is_integral_v<T>,int> =0>
    BasicModInt(T x) {
        if constexpr(is_signed_v<T>){i128 r=(i128)x%mod();if(r<0)r+=mod();value=(uint32_t)r;}
        else value=(uint32_t)((u128)x%mod());
    }
    static int mod(){return Policy::modulus();}
    /// @brief Sets a runtime modulus; rebuild all values/tables after changing it.
    /// 中文：设置动态模数；更改后必须重建所有数值和预处理表，仅动态类型可调用。
    static void set_mod(int m){Policy::set(m);}
    /// @brief Raw residue, requires 0<=x<mod(). / 原始余数，要求 0<=x<mod()。
    static BasicModInt raw(uint32_t x){assert(x<(uint32_t)mod());BasicModInt a;a.value=x;return a;}
    uint32_t val()const{return value;}
    BasicModInt& operator+=(BasicModInt b){uint32_t x=value+b.value;if(x>=(uint32_t)mod())x-=mod();value=x;return *this;}
    BasicModInt& operator-=(BasicModInt b){value=value>=b.value?value-b.value:value+(uint32_t)mod()-b.value;return *this;}
    BasicModInt& operator*=(BasicModInt b){value=(uint64_t)value*b.value%mod();return *this;}
    BasicModInt& operator/=(BasicModInt b){return *this*=b.inv();}
    BasicModInt operator+()const{return *this;}
    BasicModInt operator-()const{return BasicModInt{}-*this;}
    BasicModInt& operator++(){return *this+=1;}
    BasicModInt& operator--(){return *this-=1;}
    BasicModInt operator++(int){auto old=*this;++*this;return old;}
    BasicModInt operator--(int){auto old=*this;--*this;return old;}
    /// @brief Nonnegative power, O(log n). / 非负整数次幂，O(log n)。
    BasicModInt pow(ll n)const{return nt::pow_mod(value,n,mod());}
    /// @brief Extended-Euclidean inverse; throws if no inverse exists.
    /// 中文：扩展欧几里得求逆，不可逆则抛出异常；支持合数模数。
    BasicModInt inv()const{return nt::inv_mod(value,mod());}
    friend BasicModInt operator+(BasicModInt a,BasicModInt b){return a+=b;}
    friend BasicModInt operator-(BasicModInt a,BasicModInt b){return a-=b;}
    friend BasicModInt operator*(BasicModInt a,BasicModInt b){return a*=b;}
    friend BasicModInt operator/(BasicModInt a,BasicModInt b){return a/=b;}
    friend bool operator==(BasicModInt a,BasicModInt b){return a.value==b.value;}
    friend bool operator!=(BasicModInt a,BasicModInt b){return !(a==b);}
    friend ostream& operator<<(ostream& out,BasicModInt a){return out<<a.value;}
    friend istream& operator>>(istream& in,BasicModInt& a){ll x;if(in>>x)a=x;return in;}
};
/// @brief Fixed positive int modulus. / 编译期正 int 模数。
template<int M> using StaticModInt=BasicModInt<mod_detail::Fixed<M>>;
/// @brief Independent runtime modulus per Id, initially 998244353. / 每个 Id 独立动态模数，初始 998244353。
template<int Id=0> using DynamicModInt=BasicModInt<mod_detail::Runtime<Id>>;
using ModInt998244353=StaticModInt<998244353>;
using ModInt1000000007=StaticModInt<1000000007>;
}

// ---- end templa/math/ModInt.hpp ----
#include <algorithm>
using mm = xk::ModInt1000000007;
// using mm = xk::ModInt998244353;

void __INIT__() {
  // mm::set_mod(MOD);
  // prepare_factorial();
}

#define REP rep
#define RREP rrep

bool __multi__ = false;

struct XK {

  V<ll> normarlize(V<ll> A) {
    ll N = sz(A);
    V<ll> mp(N + 2, 0);
    ll po = 0;
    each(x, A)
      if(x > 0) {
        if(!mp[x]) mp[x] = ++ po;
        x = mp[x];
      }
    return A;
  }

  V<ll> canonical(V<ll> A) {
    A = normarlize(A);
    auto B = A;
    reverse(all(B));
    B = normarlize(B);
    return min(A, B);
  }

  void solve() {
    LL(N, M);
    const V<ll> EMPTY(N, 0), DONE(N, -1);
    V<map<V<ll>, ll>> id_(N);
    V<V<V<ll>>> S(N);
    V<V<AR<ll, 2>>> nxt(N);
    queue<pll> q;

    auto get = [&](ll r, const V<ll>& A) -> int {
      auto it = id_[r].find(A);
      if(it != id_[r].end()) return it->second;
      int id = sz(S[r]);
      id_[r][A] = id;
      S[r].push(A);
      nxt[r].push(AR<ll, 2>{-1, -1});
      q.push({r, id});
      return id;
    };

    int id_empty = get(0, EMPTY);

    while(sz(q) != 0) {
      auto [r, id] = q.front();
      q.pop();
      ll nr = (r + 1 == N ? 0 : r + 1);
      V<ll> A = S[r][id];

      auto tonext = [&](V<ll> NA) -> ll {
        if(NA == EMPTY || NA == DONE) return get(nr, NA);
        return get(nr, nr == 0 ? canonical(NA) : normarlize(NA));
      };

      if(A == DONE) {
        nxt[r][id][0] = tonext(DONE);
        continue;
      }
      if(A == EMPTY) {
        nxt[r][id][0] = tonext(EMPTY);
        auto NA = A;
        NA[r] = 1;
        nxt[r][id][1] = tonext(NA);
        continue;
      }

      ll l = A[r], u = (r > 0 ? A[r - 1] : 0);

      {
        bool le = false, o = false;
        rep(i, N) {
          if(i == r) continue;
          if(A[i] > 0) o = true;
          if(l > 0 && A[i] == l) le = true;
        }
        if(l == 0 || le) {
          auto NA = A;
          NA[r] = 0;
          nxt[r][id][0] = tonext(NA);
        } else if(!o) {
          nxt[r][id][0] = tonext(DONE);
        }
      }

      {
        auto NA = A;
        if(l == 0 && u == 0)
          NA[r] = N + 1;
        else if(l > 0 && u == 0)
          NA[r] = l;
        else if(l == 0 && u > 0)
          NA[r] = u;
        else {
          NA[r] = u;
          each(x, NA)
            if(x == l) x = u;
        }
        nxt[r][id][1] = tonext(NA);
      }
    }

    ll K0 = sz(S[0]);
    V<bool> is(K0, false);
    rep(id, K0) {
      if(S[0][id] == EMPTY) continue;
      if(S[0][id] == DONE || *max_element(all(S[0][id])) == 1) {
        is[id] = true;
      }
    }

    ll L = min(M, 2LL * K0 + 5);
    V<mm> f(K0, 0);
    f[id_empty] = 1;

    V<mm> pre;
    pre.reserve(L);

    rep(c, L) {
      rep(r, N) {
        ll nr = (r + 1 == N ? 0 : r + 1);
        V<mm> nf(sz(S[nr]), 0);
        rep(id, sz(S[r])) {
          if(f[id] == 0) continue;
          ll t0 = nxt[r][id][0], t1 = nxt[r][id][1];
          if(t0 != -1) nf[t0] += f[id];
          if(t1 != -1) nf[t1] += f[id];
        }
        swap(f, nf);
      }
      mm ans = 0;
      rep(id, K0) {
        if(is[id]) ans += f[id];
      }
      pre.push(ans);
    }

    wt(xk::extrapolate_kth(pre, M - 1).val());
  }

  void __init__() {
  }

  XK() {
    __init__();
    solve();
  }
};

signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  __INIT__();
  int t = 1;
  if(__multi__) cin >> t;
  while(t--) XK();
}

// ---- end /Users/sistine/Desktop/CODE/yukicoder/1561.cpp ----
