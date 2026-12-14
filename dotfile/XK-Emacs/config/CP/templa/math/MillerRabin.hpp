#pragma once
#include "../base.hpp"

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
