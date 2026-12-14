#pragma once
#include "../base.hpp"

/**
 * @brief 0-based permutations with composition, inverse, and exponentiation.
 * 中文：从 0 开始编号的排列，支持复合、求逆和幂运算。
 * @details Permutation::identity(n) creates the neutral permutation.
 * 中文：Permutation::identity(n) 创建单位排列。
 */
// Permutation composition and exponentiation.
// 中文：排列的复合与幂运算。
struct Permutation { // 0-indexed
    vector<ll> perm;
    Permutation(initializer_list<ll>&& perm): perm(perm) {}
    Permutation(vector<ll>&& perm): perm(perm) {}
    template<class T> Permutation(const initializer_list<T>& perm): perm(perm.begin(), perm.end()) {}
    template<class T> Permutation(const vector<T>& perm): perm(perm.begin(), perm.end()) {}
    static Permutation identity(ll n) { vector<ll> ans(n); iota(ans.begin(), ans.end(), 0); return ans; }
    /// @brief Returns the inverse permutation.
    /// 中文：返回逆排列。
    Permutation inv() const { vector<ll> ans(perm.size()); for(ll i = 0; i < perm.size(); i++) ans[perm[i]] = i; return ans; }
    Permutation operator* (const Permutation& x) const { vector<ll> ans(perm.size()); for(ll i = 0; i < perm.size(); i++) ans[i] = perm[x.perm[i]]; return ans; }
    Permutation& operator*=(const Permutation& x) { vector<ll> ans(perm.size()); for(ll i = 0; i < perm.size(); i++) ans[i] = perm[x.perm[i]]; perm.swap(ans); return *this; }
    /// @brief Returns the permutation composed with itself x times.
    /// 中文：返回当前排列复合自身 x 次的结果。
    Permutation pow(ll x) const {
        Permutation ans = identity(perm.size()), cnt = *this;
        while(x){
            if(x & 1) ans *= cnt;
            x /= 2;
            cnt *= cnt;
        }
        return ans;
    }
};
