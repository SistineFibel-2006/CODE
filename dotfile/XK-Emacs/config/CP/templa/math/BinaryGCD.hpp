#pragma once
#include "../base.hpp"

/**
 * @brief Binary gcd for unsigned 64-bit integers.
 * 中文：无符号 64 位整数的二进制 gcd。
 * @details Uses count-trailing-zero operations; requires C++20.
 * 中文：使用计算末尾零的操作；需要 C++20。
 */
u64 ctz(u64 x) { return countr_zero(x); }
/// @brief Returns gcd(x,y) using Stein's binary gcd algorithm.
/// 中文：使用 Stein 二进制 gcd 算法返回 gcd(x,y)。
u64 binary_gcd(u64 x, u64 y) {
   if(!x || !y) return x | y;
   u64 n = ctz(x), m = ctz(y);
   x >>= n, y >>= m;
   while(x != y) {
      if(x > y) x = (x - y) >> ctz(x - y);
      else y = (y - x) >> ctz(y - x);
   }
   return x << min(n, m);
}
