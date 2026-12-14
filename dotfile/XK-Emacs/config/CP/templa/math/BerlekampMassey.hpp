#pragma once
#include "../base.hpp"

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
