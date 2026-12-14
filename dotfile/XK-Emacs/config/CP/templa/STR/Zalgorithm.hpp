#pragma once
#include "../base.hpp"

/**
 * @brief Z-function for a string.
 * 中文：字符串的 Z 函数。
 * @details Z(s)[i] is the longest common prefix length of s and s.substr(i).
 * 中文：Z(s)[i] 表示 s 与后缀 s.substr(i) 的最长公共前缀长度。
 */
// Z[i] := LCP(s, s[i:])
// 中文：Z[i] 表示 s 与从 i 开始的后缀的最长公共前缀长度。
// abacaba -> 7010301
/** @brief Returns the Z-array where Z[i] is LCP(s, s.substr(i)).
 * 中文：返回 Z 数组，其中 Z[i] 是 s 与 s.substr(i) 的最长公共前缀长度。
 */
inline auto Z(const string& s) {
   ll n = sz(s), l = -1, r = -1;
   vector<ll> z(n, n);
   rep(i, 1, n) {
      ll& x = z[i] = i < r ? min(r - i, z[i - l]) : 0;
      while(i + x < n && s[i + x] == s[x]) x++;
      if(i + x > r) l = i, r = i + x;
   }
   return z;
}
