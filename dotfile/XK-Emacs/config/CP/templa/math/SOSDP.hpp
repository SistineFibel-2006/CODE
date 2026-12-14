#pragma once
#include "../base.hpp"

/**
 * @brief Subset/superset zeta transforms and proper-submask iteration.
 * 中文：子集/超集 zeta 变换及真子集枚举。
 * @details The transform functions return a transformed copy of an array of length 2^n.
 * 中文：变换函数返回输入数组的变换副本；输入长度必须为 2^n。
 */
/**
 * @brief Subset and superset zeta transforms.
 * 中文：子集和超集 zeta 变换。
 * @details Returns a transformed copy of the input array. The input length
 * 中文：返回输入数组的变换副本。输入长度
 * must be exactly 2^n. Use subset_zeta for sums over T subset S and
 * 中文：必须恰好为 2^n。对 T ⊆ S 的求和使用 subset_zeta，对
 * superset_zeta for sums over T superset S.
 * 中文：T ⊇ S 的求和使用 superset_zeta。
 */
template<class T>
vector<T> subset_zeta(vector<T> values, int n) {
    assert(n >= 0 && n < 63 && values.size() == (1LL << n));
    for (int bit = 0; bit < n; ++bit)
        for (int mask = 0; mask < (1LL << n); ++mask)
            if (mask >> bit & 1) values[mask] += values[mask ^ (1LL << bit)];
    return values;
}

/** @brief Superset zeta transform: result[S] = sum(values[T]) for every T containing S.
 * 中文：超集 zeta 变换：result[S] 等于所有包含 S 的 T 对应 values[T] 之和。 */
template<class T>
vector<T> superset_zeta(vector<T> values, int n) {
    assert(n >= 0 && n < 63 && values.size() == (1LL << n));
    for (int bit = 0; bit < n; ++bit)
        for (int mask = 0; mask < (1LL << n); ++mask)
            if (!(mask >> bit & 1)) values[mask] += values[mask ^ (1LL << bit)];
    return values;
}

/** @brief Calls f(mask) once for each nonempty proper submask of mask.
 * 中文：对 mask 的每个非空真子集调用一次 f(sub)。 */
template<class F>
void for_each_nonempty_proper_submask(int mask, F&& f) {
    for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) f(sub);
}
