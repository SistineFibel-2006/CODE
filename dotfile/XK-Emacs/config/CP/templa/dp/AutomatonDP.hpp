#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief Counts accepted weighted walks of lengths 0..terms-1 in a fixed finite automaton.
 * 中文：固定有限状态自动机中，计算长度 0..terms-1 的接受路径权值和。
 * @details edges[u] holds {v,weight}; parallel edges add contributions. Initial weights and accept flags have state-count size.
 * 中文：edges[u] 存 {终点,权重}，重边分别贡献；initial 和 accepting 长度等于状态数。
 * O(terms*(states+edges)) time, O(states+terms) space. Transition is constant across steps: suitable for BM over a field.
 * 中文：O(项数*(状态数+边数)) 时间、O(状态数+项数) 空间；每步转移不变时，可在域上配合 BM。
 * Count supports zero, addition and multiplication; no division is used here.
 * 中文：Count 支持零、加法和乘法即可，本函数不使用除法。 */
template<class Count>
vector<Count> automaton_count_prefix(const vector<vector<pair<int,Count>>>& edges,
    const vector<Count>& initial,const vector<bool>& accepting,int terms){
    int n=edges.size();if(terms<0 || initial.size()!=edges.size() || accepting.size()!=edges.size())throw invalid_argument("invalid automaton shape");
    for(const auto& row:edges)for(const auto& [v,w]:row)if(v<0 || v>=n)throw out_of_range("automaton target");
    vector<Count> result(terms),ways=initial;
    for(int step=0;step<terms;++step){
        for(int u=0;u<n;++u)if(accepting[u])result[step]+=ways[u];
        if(step+1==terms)break;
        vector<Count> next(n);for(int u=0;u<n;++u)for(const auto& [v,w]:edges[u])next[v]+=ways[u]*w;ways.swap(next);
    }return result;
}
/** @brief Minimum cost to assign n positions nondecreasing states 0..states-1; states may be skipped.
 * 中文：将 n 个位置分配到非递减状态 0..states-1 的最小代价，允许某些阶段为空（耳 DP）。
 * @details cost(i,s) returns optional<ll>; nullopt forbids assigning i to s. Empty input costs zero.
 * 中文：cost(i,s) 返回 optional<ll>，nullopt 表示该位置不可选此状态，空输入代价为零。
 * Prefix minima yield O(n*states) time/O(states) space; signed costs are allowed, arithmetic overflow throws.
 * 中文：前缀最小值优化到 O(n*状态数) 时间/O(状态数) 空间；支持负代价，ll 溢出抛异常。 */
template<class Cost> optional<ll> monotone_state_min_cost(int n,int states,Cost cost){
    if(n<0 || states<=0)throw invalid_argument("invalid monotone-state DP shape");
    vector<optional<ll>> ways(states,0LL);
    for(int i=0;i<n;++i){vector<optional<ll>> next(states);optional<ll> prefix;
        for(int s=0;s<states;++s){if(ways[s])detail::minimize(prefix,*ways[s]);optional<ll> w=cost(i,s);
            if(prefix && w)next[s]=detail::checked_add(*prefix,*w);}
        ways.swap(next);
    }
    optional<ll> result;for(auto value:ways)if(value)detail::minimize(result,*value);return result;
}
}
