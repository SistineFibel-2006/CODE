#pragma once
#include "../base.hpp"

/**
 * @brief Prefix-function / KMP table for a string.
 * 中文：字符串的前缀函数（KMP）表。
 * @details KMP(s)[i] is the longest proper border length of s[0..i].
 * 中文：KMP(s)[i] 是前缀 s[0..i] 的最长相同真前后缀长度。
 */
// kmp[i] := max{ l ≤ i | s[:l] == s[(i+1)-l:i+1] }
// 中文：kmp[i] 是满足前缀 s[:l] 与以 i 结尾、长度为 l 的子串相等的最大 l。
// abacaba -> 0010123
/** @brief Builds the prefix-function table for s; each value is a length.
 * 中文：构造字符串 s 的前缀函数表；每项表示匹配长度。 */
inline auto KMP(const string& s) {
   vector<ll> p(sz(s));
   rep(i, 1, sz(s)) {
      ll g = p[i - 1];
      while(g && s[i] != s[g]) g = p[g - 1];
      p[i] = g + (s[i] == s[g]);
   }
   return p;
}

/** @brief Finds all overlapping pattern occurrences in text in O(text.size()+pattern.size()).
 * 中文：O(文本长+模式长) 查找模式串在文本中的全部匹配，允许重叠。
 * @details Returns zero-based start positions. Empty pattern matches every boundary 0..text.size().
 * 中文：返回从 0 开始的匹配起点；空模式串匹配所有边界 0..text.size()。 */
inline vector<ll> kmp_find_all(const string& text,const string& pattern) {
    vector<ll> positions;
    if(pattern.empty()){positions.resize(text.size()+1);iota(positions.begin(),positions.end(),0LL);return positions;}
    auto prefix=KMP(pattern);ll matched=0;
    for(ll i=0;i<(ll)text.size();++i){
        while(matched && text[i]!=pattern[matched])matched=prefix[matched-1];
        if(text[i]==pattern[matched])++matched;
        if(matched==(ll)pattern.size()){positions.push_back(i+1-matched);matched=prefix[matched-1];}
    }
    return positions;
}
