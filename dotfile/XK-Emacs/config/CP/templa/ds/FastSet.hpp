#pragma once
#include "../base.hpp"

/**
 * @brief Hierarchical bitset supporting predecessor and successor queries.
 * 中文：支持前驱和后继查询的分层位集。
 * @details Stores an integer universe [0,n); use set/reset, next, and prev.
 * 中文：维护整数全集 [0,n)；使用 set/reset、next 和 prev。
 * next(i) is strict (first stored value greater than i); prev(i) is strict.
 * 中文：next(i) 严格返回大于 i 的最小已存值；prev(i) 严格返回小于 i 的最大已存值。
 */
// using u64 = uint64_t;
const u64 B = 64;
struct FastSet {
   u64 n;
   vector<vector<u64>> a;
   FastSet(u64 n_) : n(n_) {
      do a.emplace_back(n_ = (n_ + B - 1) / B);
      while(n_ > 1);
   }
   // bool operator[](ll i) const { return a[0][i / B] >> (i % B) & 1; }
   /// @brief Inserts i into the set; requires 0 <= i < n.
   /// 中文：将 i 插入集合；要求 0 <= i < n。
   void set(ll i) {
      for(auto& v : a) {
         v[i / B] |= 1ULL << (i % B);
         i /= B;
      }
   }
   /// @brief Removes i from the set; requires 0 <= i < n.
   /// 中文：从集合中删除 i；要求 0 <= i < n。
   void reset(ll i) {
      for(auto& v : a) {
         v[i / B] &= ~(1ULL << (i % B));
         if(v[i / B]) break;
         i /= B;
      }
   }
   /// @brief Returns the smallest stored value greater than i, or n if absent.
   /// 中文：返回大于 i 的最小集合元素；不存在时返回 n。
   ll next(ll i) {
      rep(h, 0, sz(a)) {
         i++;
         if(i / B >= sz(a[h])) break;
         u64 d = a[h][i / B] >> (i % B);
         if(d) {
            i += countr_zero(d);
            while(h--) i = i * B + countr_zero(a[h][i]);
            return i;
         }
         i /= B;
      }
      return n;
   }
   /// @brief Returns the largest stored value less than i, or -1 if absent.
   /// 中文：返回小于 i 的最大集合元素；不存在时返回 -1。
   ll prev(ll i) {
      rep(h, 0, sz(a)) {
         i--;
         if(i < 0) break;
         u64 d = a[h][i / B] << (~i % B);
         if(d) {
            i -= countl_zero(d);
            while(h--) i = i * B + (bit_width(a[h][i]) - 1);
            return i;
         }
         i /= B;
      }
      return -1;
   }
};
