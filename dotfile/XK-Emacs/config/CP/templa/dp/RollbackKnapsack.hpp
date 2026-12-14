#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief Dynamic 0/1 subset-sum counting with insertion/deletion, O(capacity) per operation.
 * 中文：支持插入/删除的 0/1 子集和计数，每次 O(容量)，同重量的不同物品分别计数。
 * @details Positive weights only. Count supports +,- (modint, including composite modulus, works).
 * 中文：重量必须为正；Count 支持加减即可，支持合数模数的模整数，不需要除法。
 * Insert downward; erase upward inverts multiplication by (1+x^w). Keep the modulus fixed.
 * 中文：插入倒序、删除正序，逆转乘以 (1+x^w) 的转移；使用期间模数不可变化。 */
template<class Count> class RollbackKnapsack {
    vector<Count> ways;
    map<int,int> multiplicity;
public:
    explicit RollbackKnapsack(int capacity){detail::capacity(capacity);ways.resize(capacity+1);ways[0]=Count(1);}
    /// @brief Inserts one distinct item with positive weight. / 插入一件正重量物品。
    void insert(int weight){if(weight<=0)throw invalid_argument("weight must be positive");++multiplicity[weight];
        for(int s=(int)ways.size()-1;s>=weight;--s)ways[s]+=ways[s-weight];}
    /// @brief Deletes one existing item; missing items throw before modifying DP.
    /// 中文：删除一件已有物品；不存在时先抛异常，不修改 DP。
    void erase(int weight){auto it=multiplicity.find(weight);if(it==multiplicity.end())throw invalid_argument("item not present");
        if(--it->second==0)multiplicity.erase(it);
        for(int s=weight;s<(int)ways.size();++s)ways[s]-=ways[s-weight];}
    /// @brief Ways to obtain exactly sum, 0<=sum<=capacity. / 恰好凑出 sum 的方案数。
    Count count(int total)const{return ways.at(total);}
    /// @brief Read-only counts for all sums, including the empty subset at zero.
    /// 中文：只读访问全部和的方案数，0 处包含空集。
    const vector<Count>& values()const{return ways;}
};
}
