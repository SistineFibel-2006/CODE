#pragma once
#include "../base.hpp"

/**
 * @brief Extended Euclidean algorithm.
 * 中文：扩展欧几里得算法。
 * @details Returns gcd(a,b) and writes Bezout coefficients x,y.
 * 中文：返回 gcd(a,b)，并将裴蜀系数写入 x、y。
 */
/** @brief Writes Bezout coefficients x,y and returns gcd(a,b).
 * 中文：将裴蜀系数写入 x、y，并返回 gcd(a,b)。
 */
ll extgcd(ll a, ll b, ll& x, ll& y) {
   // assert(a >= 0 && b >= 0);
   if(!b) return x = 1, y = 0, a;
   ll d = extgcd(b, a % b, y, x);
   y -= a / b * x;
   return d;
}
