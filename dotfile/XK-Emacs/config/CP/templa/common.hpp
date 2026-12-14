#pragma once
#include "base.hpp"
#include "vec.hpp"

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
