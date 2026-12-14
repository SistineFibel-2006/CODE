#pragma once
#include "../base.hpp"
#include "../modint.hpp"

/**
 * @brief Optimized number-theoretic transform for the custom mm type.
 * 中文：自定义 mm 类型的优化数论变换。
 * @details Requires modint.hpp; alternative implementation to FFT.hpp.
 * 中文：依赖 modint.hpp；这是 FFT.hpp 的另一种实现。
 */
// modint を u32 にして加減算を真面目にやると速い
// 中文：内部使用 u32 执行模运算可以提升性能。
mm g = 3;  // 原始根
/// @brief Applies the optimized forward number-theoretic transform in place.
/// 中文：原地执行优化的正向数论变换。
void fft(vector<mm>& a) {
   ll n = sz(a);
   assert(n > 0 && (n & (n - 1)) == 0 && (mod - 1) % n == 0);
   ll lg = bit_width((uint64_t)n) - 1;
   static auto z = [] {
      vector<mm> z(30);
      mm s = 1;
      rep(i, 2, 32) {
         z[i - 2] = s * g.pow(mod >> i);
         s *= g.inv().pow(mod >> i);
      }
      return z;
   }();
   rep(l, 0, lg) {
      ll w = 1 << (lg - l - 1);
      mm s = 1;
      rep(k, 0, 1 << l) {
         ll o = k << (lg - l);
         rep(i, o, o + w) {
            mm x = a[i], y = a[i + w] * s;
            a[i] = x + y;
            a[i + w] = x - y;
         }
         s *= z[countr_zero<uint64_t>(~k)];
      }
   }
}
// コピペ
void ifft(vector<mm>& a) {
   ll n = sz(a);
   assert(n > 0 && (n & (n - 1)) == 0 && (mod - 1) % n == 0);
   ll lg = bit_width((uint64_t)n) - 1;
   static auto z = [] {
      vector<mm> z(30);
      mm s = 1;
      rep(i, 2, 32) {  // g を逆数に
         z[i - 2] = s * g.inv().pow(mod >> i);
         s *= g.pow(mod >> i);
      }
      return z;
   }();
   for(ll l = lg; l--;) {  // 逆順に
      ll w = 1 << (lg - l - 1);
      mm s = 1;
      rep(k, 0, 1 << l) {
         ll o = k << (lg - l);
         rep(i, o, o + w) {
            mm x = a[i], y = a[i + w];  // *s を下に移動
            a[i] = x + y;
            a[i + w] = (x - y) * s;
         }
         s *= z[countr_zero<uint64_t>(~k)];
      }
   }
}
/// @brief Multiplies two polynomials using the optimized transform.
/// 中文：使用优化变换计算两个多项式的乘积。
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
   ifft(a);
   a.resize(s);
   return a;
}
