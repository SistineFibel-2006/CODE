#pragma once
#include "BerlekampMassey.hpp"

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
