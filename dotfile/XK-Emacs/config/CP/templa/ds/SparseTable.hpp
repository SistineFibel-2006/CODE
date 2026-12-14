#pragma once
#include "../base.hpp"
#include <stdexcept>

/// @brief Minimum operation for SparseTable. / ST 表的最小值运算。
template<class T> struct SparseTableMinOp {
    T operator()(const T& a, const T& b) const { return std::min(a, b); }
};

/// @brief Maximum operation for SparseTable. / ST 表的最大值运算。
template<class T> struct SparseTableMaxOp {
    T operator()(const T& a, const T& b) const { return std::max(a, b); }
};

/// @brief GCD operation for nonnegative integers. / 非负整数的最大公约数运算。
template<class T> struct SparseTableGcdOp {
    T operator()(const T& a, const T& b) const { return std::gcd(a, b); }
};

/**
 * @brief Static sparse table; zero-based indices, nonempty half-open queries [l,r).
 * 中文：静态 ST 表；下标从 0 开始，查询非空左闭右开区间 [l,r)。
 * @tparam T Element and aggregate type. / 元素和聚合结果类型。
 * @tparam Op Const-callable associative, idempotent operation; defaults to minimum.
 * 中文：可常量调用、满足结合律与幂等律的运算，默认取最小值。
 * @details op(op(a,b),c)=op(a,op(b,c)) and op(x,x)=x are required.
 * 中文：必须满足结合律及 op(x,x)=x，支持 min/max/gcd/按位 AND/OR，不适用 sum/XOR。
 * Build O(n log n) time/space, query O(1), assuming constant-time operations/copies.
 * 中文：运算和复制为 O(1) 时，预处理时间/空间 O(n log n)，查询 O(1)。
 * No point updates: call build() to replace the entire array. No identity element is needed.
 * 中文：不支持单点修改，使用 build() 整体重建；不需要单位元。
 * With assertions enabled and equality-comparable T, build checks idempotence of stored values
 * and associativity on consecutive input triples. These checks cannot prove the laws in general.
 * 中文：启用断言且 T 支持 == 时，构建会检查所有存储值的幂等律及相邻输入三元组的结合律；不能保证检出所有非法运算。
 * Defining NDEBUG removes these checks; types without equality skip them. Operations must be pure.
 * 中文：定义 NDEBUG 后移除检查；不支持相等比较的类型跳过检查。运算必须无副作用。
 * Example: SparseTable<ll> st(a); auto minimum=st.query(0,a.size());
 * 中文：示例：SparseTable<ll> st(a); auto minimum=st.query(0,a.size());
 */
template<class T, class Op = SparseTableMinOp<T>>
class SparseTable {
    Op op;
    ll n = 0;
    vector<int> logarithm;
    vector<vector<T>> table;
#ifndef NDEBUG
    template<class U, class = void> struct HasEquality : std::false_type {};
    template<class U> struct HasEquality<U, std::void_t<decltype(
        static_cast<bool>(std::declval<const U&>() == std::declval<const U&>()))>> : std::true_type {};

    void assert_idempotent(const T& value) const {
        if constexpr (HasEquality<T>::value)
            assert(static_cast<bool>(op(value, value) == value) &&
                   "SparseTable: op must be idempotent (op(x,x)==x); sum/XOR are unsupported");
    }
    void assert_associative(const T& a, const T& b, const T& c) const {
        if constexpr (HasEquality<T>::value)
            assert(static_cast<bool>(op(op(a, b), c) == op(a, op(b, c))) &&
                   "SparseTable: op must be associative (op(op(a,b),c)==op(a,op(b,c)))");
    }
#endif
public:
    /// @brief Copies values and builds; vector<T>, vec<T> and V<T> are accepted. Empty input is allowed.
    /// 中文：复制数组并构建，支持 vector<T>、vec<T>、V<T>；允许空数组，但不能查询空区间。
    explicit SparseTable(const vector<T>& values = {}, Op operation = Op{})
        : op(std::move(operation)) { build(values); }

    /// @brief Replaces the array and rebuilds in O(n log n), keeping the same operation.
    /// 中文：替换整个数组并在 O(n log n) 内重建，保留原运算；支持重复调用和空数组。
    /// Debug builds check available values/triples when T supports equality; NDEBUG disables checks.
    /// 中文：启用断言且 T 可比较相等时检查已有值/三元组；NDEBUG 关闭检查，检查不构成正确性证明。
    void build(const vector<T>& values) {
        n = (ll)values.size();
#ifndef NDEBUG
        for (const auto& value : values) assert_idempotent(value);
        for (ll i = 2; i < n; ++i) assert_associative(values[i - 2], values[i - 1], values[i]);
#endif
        logarithm.assign(n + 1, 0);
        for (ll i = 2; i <= n; ++i) logarithm[i] = logarithm[i / 2] + 1;
        table.clear();
        if (n == 0) return;
        table.reserve(logarithm[n] + 1);
        table.push_back(values);
        for (int k = 1; k <= logarithm[n]; ++k) {
            ll width = 1LL << k, half = width / 2;
            vector<T> row;
            row.reserve(n - width + 1);
            for (ll i = 0; i <= n - width; ++i) {
                row.push_back(op(table[k - 1][i], table[k - 1][i + half]));
#ifndef NDEBUG
                assert_idempotent(row.back());
#endif
            }
            table.push_back(std::move(row));
        }
    }

    /// @brief Number of original elements. / 原数组的元素个数。
    ll size() const { return n; }

    /// @brief Whether the original array is empty. / 原数组是否为空。
    bool empty() const { return n == 0; }

    /** @brief Aggregate of [l,r) in O(1); requires 0 <= l < r <= size().
     * 中文：O(1) 查询 [l,r) 的聚合值，要求 0 <= l < r <= size()。
     * @throws std::out_of_range For empty, reversed or out-of-bounds ranges.
     * 中文：空区间、反向区间或越界时抛出 std::out_of_range。
     * Overlapping blocks require idempotence; inclusive [l,r] should be queried as query(l,r+1).
     * 中文：两个块可能重叠，因此运算必须幂等；闭区间 [l,r] 请调用 query(l,r+1)。 */
    T query(ll l, ll r) const {
        if (l < 0 || l >= r || r > n) throw std::out_of_range("invalid SparseTable range");
        int k = logarithm[r - l];
        return op(table[k][l], table[k][r - (1LL << k)]);
    }

    /// @brief Alias of query(l,r), with the same nonempty [l,r) contract.
    /// 中文：query(l,r) 的别名，采用相同的非空左闭右开区间约定。
    T get(ll l, ll r) const { return query(l, r); }
};

/// @brief Deduce element/operation types from vec<T> or V<T>. / 从 vec<T> 或 V<T> 自动推导元素和运算类型。
template<class T, class Op = SparseTableMinOp<T>>
SparseTable(const vec<T>&, Op = Op{}) -> SparseTable<T, Op>;

/// @brief Static range minimum; same as SparseTable<T>. / 静态区间最小值，等同于 SparseTable<T>。
template<class T> using SparseTableMin = SparseTable<T, SparseTableMinOp<T>>;
/// @brief Static range maximum. / 静态区间最大值。
template<class T> using SparseTableMax = SparseTable<T, SparseTableMaxOp<T>>;
/// @brief Static range GCD of nonnegative integers. / 非负整数的静态区间最大公约数。
template<class T> using SparseTableGcd = SparseTable<T, SparseTableGcdOp<T>>;
