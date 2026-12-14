#pragma once
#include "../base.hpp"
#include "../modint.hpp"

/**
 * @brief Number-theoretic transform and polynomial multiplication for the custom mm type.
 * 中文：自定义 mm 类型的数论变换和多项式乘法。
 * @details Requires modint.hpp; use only one of FFT.hpp and FFT_fast.hpp.
 * 中文：依赖 modint.hpp；FFT.hpp 与 FFT_fast.hpp 只能选择一个使用。
 */
// {998244353, 3}, {1811939329, 13}, {2013265921, 31}
mm g = 3;  // 原始根
/// @brief Transforms a power-of-two coefficient vector in place.
/// 中文：原地变换长度为 2 的幂的系数向量。
void fft(vector<mm>& a) {
   ll n = sz(a);
   assert(n > 0 && (n & (n - 1)) == 0 && (mod - 1) % n == 0);
   ll lg = bit_width((uint64_t)n) - 1;
   assert((1 << lg) == n);
   vector<mm> b(n);
   rep(l, 1, lg + 1) {
      ll w = n >> l;
      mm s = 1, r = g.pow(mod >> l);
      for(ll u = 0; u < n / 2; u += w) {
         rep(d, 0, w) {
            mm x = a[u << 1 | d], y = a[u << 1 | w | d] * s;
            b[u | d] = x + y;
            b[n >> 1 | u | d] = x - y;
         }
         s *= r;
      }
      swap(a, b);
   }
}
/// @brief Multiplies two polynomials with the number-theoretic transform.
/// 中文：使用数论变换计算两个多项式的乘积。
vector<mm> conv(vector<mm> a, vector<mm> b) {
   if(a.empty() || b.empty()) return {};
   size_t s = sz(a) + sz(b) - 1, n = bit_ceil(s);
   // if(min(sz(a), sz(b)) <= 60) 愚直に掛け算
   // 中文：当较短多项式长度不超过约 60 时，朴素乘法可能更快。
   a.resize(n);
   b.resize(n);
   fft(a);
   fft(b);
   mm inv = mm(n).inv();
   rep(i, 0, n) a[i] *= b[i] * inv;
   reverse(1 + all(a));
   fft(a);
   a.resize(s);
   return a;
}
