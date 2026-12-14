#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/// @brief Positive integer weight and signed value. / 正整数重量、有符号价值。
struct KnapsackItem {int weight;ll value;};
/// @brief A type of indistinguishable items, with nonnegative available count.
/// 中文：一种物品及非负数量；拆分只用于最优值，不用于方案计数。
struct BoundedKnapsackItem {int weight;ll value;int count;};
/** @brief Exact-weight 0/1 knapsack; dp[w] is maximum value, nullopt means unreachable.
 * 中文：恰好重量的 0/1 背包，dp[w] 是最大价值，nullopt 表示不可达，dp[0]=0。
 * @details Positive weights, signed values; O(items*capacity) time, O(capacity) space. Weights scan downward.
 * 中文：重量须为正、价值可负；O(物品数*容量) 时间、O(容量) 空间，容量倒序更新。 */
inline vector<optional<ll>> knapsack_01(const vector<KnapsackItem>& items,int capacity){
    detail::capacity(capacity);vector<optional<ll>> result(capacity+1);result[0]=0;
    for(auto [w,v]:items){if(w<=0)throw invalid_argument("weight must be positive");
        for(int s=capacity;s>=w;--s)if(result[s-w])detail::maximize(result[s],detail::checked_add(*result[s-w],v));}
    return result;
}
/// @brief Unlimited knapsack with the same exact-weight result; ascending updates, O(items*capacity).
/// 中文：完全背包，同样返回恰好重量最优值；容量正序更新，O(种类数*容量)。
inline vector<optional<ll>> knapsack_unbounded(const vector<KnapsackItem>& items,int capacity){
    detail::capacity(capacity);vector<optional<ll>> result(capacity+1);result[0]=0;
    for(auto [w,v]:items){if(w<=0)throw invalid_argument("weight must be positive");
        for(int s=w;s<=capacity;++s)if(result[s-w])detail::maximize(result[s],detail::checked_add(*result[s-w],v));}
    return result;
}
/** @brief Bounded maximum-value knapsack via binary splitting, O(capacity*sum(log(count+1))).
 * 中文：二进制拆分多重背包求最大价值，O(容量*sum(log(数量+1)))；空间 O(容量+拆分数)。
 * @details Returns exact-weight optima; not a counting algorithm.
 * 中文：返回恰好重量最优值；重复的拆分表示可能重复计数，因此不能改成加法计方案。 */
inline vector<optional<ll>> knapsack_bounded(const vector<BoundedKnapsackItem>& items,int capacity){
    detail::capacity(capacity);vector<KnapsackItem> split;
    for(auto [w,v,count]:items){if(w<=0 || count<0)throw invalid_argument("invalid bounded item");
        ll remaining=min(count,capacity/w);
        for(ll block=1;remaining;block*=2){ll take=min(block,remaining);remaining-=take;split.push_back({(int)(w*take),detail::checked_mul(v,take)});}}
    return knapsack_01(split,capacity);
}
/// @brief Maximum over all reachable weights <=capacity; includes selecting nothing.
/// 中文：在所有可达重量中取最大值，即不超过容量的答案；包含不选物品。
inline ll knapsack_at_most(const vector<optional<ll>>& exact){ll result=0;for(auto x:exact)if(x)result=max(result,*x);return result;}

/** @brief 0/1 subset-sum reachability for sums 0..capacity; O(n*capacity), zero weights allowed.
 * 中文：0/1 部分和可达性，返回 0..capacity，O(n*capacity)，允许零重量，负重量非法。 */
inline vector<bool> subset_sum_reachable(const vector<int>& weights,int capacity){
    detail::capacity(capacity);vector<bool> result(capacity+1);result[0]=true;
    for(int w:weights){if(w<0)throw invalid_argument("negative subset weight");for(int s=capacity;s>=w;--s)result[s]=result[s] || result[s-w];}return result;
}
/** @brief Distinct-item 0/1 subset-sum counts; zero-weight items double all counts.
 * 中文：不同物品的 0/1 子集和计数；零重量物品使每个计数翻倍，O(n*capacity)。 */
template<class Count> vector<Count> subset_sum_counts(const vector<int>& weights,int capacity){
    detail::capacity(capacity);vector<Count> result(capacity+1);result[0]=Count(1);
    for(int w:weights){if(w<0)throw invalid_argument("negative subset weight");for(int s=capacity;s>=w;--s)result[s]+=result[s-w];}return result;
}
/** @brief Bounded subset-sum counts, O(types*capacity), each type has indistinguishable copies.
 * 中文：多重背包方案计数，O(种类数*容量)，每种物品的各份不可区分。
 * @details items stores {positive weight, nonnegative count}; sliding sums by residue avoid binary-split overcounting.
 * 中文：items 存 {正重量,非负数量}，按重量余数滑窗求和，避免二进制拆分导致的重复计数。 */
template<class Count> vector<Count> bounded_subset_sum_counts(const vector<pair<int,int>>& items,int capacity){
    detail::capacity(capacity);vector<Count> result(capacity+1);result[0]=Count(1);
    for(auto [w,count]:items){if(w<=0 || count<0)throw invalid_argument("invalid bounded count item");vector<Count> next(capacity+1);
        ll span=(ll)w*((ll)count+1);
        for(int residue=0;residue<=capacity && residue<w;++residue){Count window{};
            for(ll s=residue;s<=capacity;s+=w){window+=result[s];if(s>=span)window-=result[s-span];next[s]=window;}}
        result.swap(next);
    }return result;
}
}
