#pragma once
#include "../base.hpp"

/**
 * @brief Fenwick tree for point additions and prefix/range sums.
 * 中文：支持单点加、前缀和和区间和的 Fenwick 树。
 * @details Indices are 0-based; sum(r) covers [0,r).
 * 中文：下标从 0 开始；sum(r) 查询 [0,r)。
 */
/** @brief Fenwick tree for signed point additions and prefix/range sums.
 * 中文：支持有符号单点加、前缀和及区间和的 Fenwick 树。 */
struct BIT {
   vector<ll> a;
   /// @brief Creates a Fenwick tree for n zero-based elements.
   /// 中文：创建用于 n 个 0-based 元素的 Fenwick 树。
   BIT(ll n) : a(n + 1) {}
   /// @brief Adds x to A[i].
   /// 中文：将 x 加到 A[i]。
   void add(ll i, ll x) {  // A[i] += x
      i++;
      while(i < sz(a)) {
         a[i] += x;
         i += i & -i;
      }
   }
   /// @brief Returns the prefix sum over [0,r).
   /// 中文：返回 [0,r) 的前缀和。
   ll sum(ll r) {
      ll s = 0;
      while(r) {
         s += a[r];
         r -= r & -r;
      }
      return s;
   }
   /// @brief Returns the range sum over [l,r).
   /// 中文：返回 [l,r) 的区间和。
   ll sum(ll l, ll r) {
      return sum(r) - sum(l);
   }
};

/** @brief Fenwick-tree range-add/range-sum structure, using 0-based half-open ranges.
 * 中文：使用 0-based 半开区间的 Fenwick 树，支持区间加和区间和。 */
struct RangeBIT {
   BIT b1, b2;
   RangeBIT(int n = 0) : b1(n), b2(n) {}
   /// @brief Adds x to every element in [l,r).
   /// 中文：将 [l,r) 内每个元素都加上 x。
   void add(int l, int r, ll x) {
      b1.add(l, x), b1.add(r, 0 - x);
      b2.add(l, x * l), b2.add(r, - x * r);
   }
   /// @brief Returns the sum on [0,r).
   /// 中文：返回 [0,r) 的区间和。
   ll pre(int x) {
      return b1.sum(x) * x - b2.sum(x);
   }
   /// @brief Returns the sum on [l,r).
   /// 中文：返回 [l,r) 的区间和。
   ll que(int l, int r){
      return pre(r) - pre(l);
   }
};
// \sum_{i = 1}^p \sum_{j = 1}^i d_j
// = (p + 1)\sum_{j = 1}^p d_j - \sum_{j = 1}^p j * d_j

/**
 * @brief Counts inversions in a range: pairs (i, j) with i < j and compare(a[j], a[i]).
 * 中文：统计序列中的逆序对个数，即满足 i < j 且 compare(a[j], a[i]) 的下标对 (i, j) 数量。
 * @details Default compare is std::less<>, counting i < j with a[i] > a[j] (equal elements are not counted).
 * 中文：默认比较器为 std::less<>，统计满足 i < j 且 a[i] > a[j] 的严格逆序对（相等元素不计入）。
 * Uses coordinate compression + BIT in O(n log n) time and O(n) extra space.
 * 中文：内部使用离散化 + 树状数组，时间复杂度 O(n log n)，额外空间 O(n)。
 */
template<class Range, class Compare = less<>>
ll inversion_number(const Range& a, Compare compare = Compare{}) {
   using T = decay_t<decltype(*begin(a))>;
   vector<T> vals(begin(a), end(a));
   if(vals.size() <= 1) return 0;
   sort(vals.begin(), vals.end(), compare);
   vals.erase(unique(vals.begin(), vals.end(),
                     [&](const T& x, const T& y) { return !compare(x, y) && !compare(y, x); }),
              vals.end());
   ll m = sz(vals), ans = 0;
   BIT bit(m);
   for(const auto& x : a) {
      ll r = lower_bound(vals.begin(), vals.end(), x, compare) - vals.begin();
      ans += bit.sum(r + 1, m);
      bit.add(r, 1);
   }
   return ans;
}

template<class T, class Compare = less<>>
ll inversion_number(initializer_list<T> a, Compare compare = Compare{}) {
   return inversion_number<initializer_list<T>, Compare>(a, move(compare));
}

/// @brief Alias for inversion_number.
/// 中文：inversion_number 的别名。
template<class Range, class Compare = less<>>
ll count_inversions(const Range& a, Compare compare = Compare{}) {
   return inversion_number(a, move(compare));
}

template<class T, class Compare = less<>>
ll count_inversions(initializer_list<T> a, Compare compare = Compare{}) {
   return inversion_number(a, move(compare));
}

namespace xk {
using ::inversion_number;
using ::count_inversions;
}
