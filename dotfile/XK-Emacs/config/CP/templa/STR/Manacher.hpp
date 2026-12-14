#pragma once
#include "../base.hpp"

/**
 * @brief Odd-length palindrome radii for every center in a string.
 * 中文：字符串中每个中心对应的奇数长度回文半径。
 * @details Use manacher_even(s) for even-length palindromes.
 * 中文：偶数长度回文请使用 manacher_even(s)。
 */
// Computes the palindrome radius at every center.
// 中文：计算每个中心对应的回文半径。
// aaabaaa -> 1214121
// To include even-length palindromes, insert N+1 separators and subtract 1 from the radius.
// 中文：若要覆盖偶数长度回文，插入 N+1 个分隔符后将半径减 1。
// $a$a$a$b$a$a$a$ -> 123432181234321
/** @brief Odd-palindrome radii r[i], including each character center; O(n).
 * 中文：奇数回文半径 r[i]，包含字符中心，复杂度 O(n)。
 * @details The palindrome is [i-r[i]+1,i+r[i]), length 2*r[i]-1. Empty input returns empty output.
 * 中文：回文区间为 [i-r[i]+1,i+r[i])，长度为 2*r[i]-1；空输入返回空数组。 */
inline auto manacher(const string& s) {
   ll n = sz(s), i = 0, j = 0;
   vector<ll> r(n);
   while(i < n) {
      while(i >= j && i + j < n && s[i - j] == s[i + j]) j++;
      r[i] = j;
      ll k = 1;
      while(i >= k && i + k < n && k + r[i - k] < j) {
         r[i + k] = r[i - k];
         k++;
      }
      i += k, j -= k;
   }
   return r;
}

/** @brief Even palindrome radii d[i], centered between i-1 and i; O(n).
 * 中文：偶数回文半径 d[i]，中心在 i-1 与 i 之间，复杂度 O(n)。
 * @details The palindrome is [i-d[i],i+d[i]), length 2*d[i]. d[0]=0; empty input returns empty output.
 * 中文：回文区间为 [i-d[i],i+d[i])，长度为 2*d[i]；d[0]=0，空输入返回空数组。 */
inline vector<ll> manacher_even(const string& s) {
    ll n=(ll)s.size();vector<ll> d(n);ll left=0,right=-1;
    for(ll i=0;i<n;++i){
        ll radius=i>right?0:min(d[left+right-i+1],right-i+1);
        while(i-radius-1>=0 && i+radius<n && s[i-radius-1]==s[i+radius])++radius;
        d[i]=radius;if(i+radius-1>right){left=i-radius;right=i+radius-1;}
    }
    return d;
}
