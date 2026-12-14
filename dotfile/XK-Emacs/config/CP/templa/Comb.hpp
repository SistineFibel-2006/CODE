#pragma once
#include "base.hpp"

/**
 * @brief Factorial and inverse-factorial tables for combinations modulo 998244353.
 * 中文：用于模 998244353 组合数计算的阶乘和逆阶乘表。
 * @details Construct Comb(max_n), then call C(n,k). Requires prime modulus 998244353.
 * 中文：构造 Comb(max_n) 后调用 C(n,k)；模数必须为质数 998244353。
 */
const ll mod = 998244353;
struct mm {
   ll x;
   mm(ll x_ = 0) : x(x_ % mod) {
      if(x < 0) x += mod;
   }
   friend mm operator+(mm a, mm b) { return a.x + b.x; }
   friend mm operator-(mm a, mm b) { return a.x - b.x; }
   friend mm operator*(mm a, mm b) { return a.x * b.x; }
   friend mm operator/(mm a, mm b) { return a * b.inv(); }

   friend mm& operator+=(mm& a, mm b) { return a = a.x + b.x; }
   friend mm& operator-=(mm& a, mm b) { return a = a.x - b.x; }
   friend mm& operator*=(mm& a, mm b) { return a = a.x * b.x; }
   friend mm& operator/=(mm& a, mm b) { return a = a * b.inv(); }
   mm inv() const { return pow(mod - 2); }
   mm pow(ll b) const {
      mm a = *this, c = 1;
      while(b) {
         if(b & 1) c *= a;
         a *= a;
         b >>= 1;
      }
      return c;
   }
};
struct Comb {
private:
    vector<mm> fact;
    vector<mm> invf;
public:
    Comb(int _n) {
        fact.resize(_n + 1);
        invf.resize(_n + 1);
        fact[0] = 1;
        rep(i, 1, _n + 1) fact[i] = fact[i - 1] * i;
        invf[_n] = fact[_n].inv();
        for(int i = _n; i > 0; i --) invf[i - 1] = invf[i] * i;
    }
    /// @brief Returns the binomial coefficient C(n,k), or zero for invalid k.
    /// 中文：返回二项式系数 C(n,k)；k 越界时返回 0。
    mm C(int n, int k) {
        if(k < 0 || k > n) return 0;
        return fact[n] * invf[k] * invf[n - k];
    }
};
