#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
namespace detail {
inline size_t subset_size(int n,int limit){if(n<0 || n>limit)throw invalid_argument("subset DP exceeds documented size limit");return size_t(1)<<n;}
}
/** @brief Perfect bipartite matching count, O(n*2^n) time/O(2^n) space, n<=22.
 * 中文：二分图完美匹配计数，O(n*2^n) 时间/O(2^n) 空间，n<=22。
 * @details allowed[i][j] permits matching row i to column j; dp[mask] has assigned popcount(mask) rows.
 * 中文：allowed[i][j] 表示可匹配，dp[mask] 已处理 popcount(mask) 行；空矩阵返回 1。 */
template<class Count,class Matrix> Count perfect_matching_count(const Matrix& allowed){
    int n=allowed.size();size_t size=detail::subset_size(n,22);
    for(const auto& row:allowed)if((int)row.size()!=n)throw invalid_argument("matching matrix must be square");
    vector<Count> ways(size);ways[0]=Count(1);
    for(size_t mask=0;mask+1<size;++mask){int row=popcount(mask);
        for(int col=0;col<n;++col)if(!(mask&(size_t(1)<<col)) && allowed[row][col])ways[mask|(size_t(1)<<col)]+=ways[mask];}
    return ways.back();
}
/** @brief Minimum Hamiltonian path from start; start=-1 permits any start. Optional return-to-start cycle.
 * 中文：最小哈密顿路径，start=-1 表示任意起点；cycle=true 表示回到指定起点的回路。
 * @details Directed matrix cost[u][v] uses nullopt for absent edges; signed weights, n<=20.
 * 中文：有向代价矩阵用 nullopt 表示无边，支持负权，n<=20；回路要求指定起点。
 * O(n^2*2^n) time/O(n*2^n) space; n=20 may use about 320 MiB. Empty/singleton tours cost 0.
 * 中文：O(n²*2^n) 时间/O(n*2^n) 空间，n=20 可能约 320 MiB；空/单点费用为 0，无解返回 nullopt。 */
inline optional<ll> hamiltonian_min_cost(const vector<vector<optional<ll>>>& cost,int start=-1,bool cycle=false){
    int n=cost.size();size_t size=detail::subset_size(n,20);
    for(const auto& row:cost)if((int)row.size()!=n)throw invalid_argument("Hamiltonian matrix must be square");
    if(start<-1 || (n && start>=n) || (cycle && start<0))throw invalid_argument("invalid Hamiltonian start");
    if(!n || n==1)return 0LL;
    vector<optional<ll>> dp(size*n);
    for(int v=0;v<n;++v)if(start==-1 || start==v)dp[(size_t(1)<<v)*n+v]=0;
    for(size_t mask=1;mask<size;++mask)for(int u=0;u<n;++u)if(dp[mask*n+u])
        for(int v=0;v<n;++v)if(!(mask&(size_t(1)<<v)) && cost[u][v])
            detail::minimize(dp[(mask|(size_t(1)<<v))*n+v],detail::checked_add(*dp[mask*n+u],*cost[u][v]));
    optional<ll> answer;
    for(int v=0;v<n;++v)if(dp[(size-1)*n+v]){
        if(cycle){if(cost[v][start])detail::minimize(answer,detail::checked_add(*dp[(size-1)*n+v],*cost[v][start]));}
        else detail::minimize(answer,*dp[(size-1)*n+v]);
    }return answer;
}
/** @brief Maximum sum of group scores over a partition of the full set; group_score[mask]=nullopt forbids that group.
 * 中文：将全集划分为非空组，最大化组分数之和；group_score[mask]=nullopt 表示不允许该组。
 * @details Array length is 2^n, n<=20; score[0] is ignored. O(3^n) time/O(2^n) space (practical n often <=16).
 * 中文：数组长度 2^n，n<=20，忽略 score[0]；O(3^n) 时间/O(2^n) 空间，实际通常 n<=16。
 * Enumerates the group containing the lowest set bit, avoiding repeated group orderings; empty set scores 0.
 * 中文：枚举包含最低位元素的组，避免组顺序重复；空集得分 0，无可行划分返回 nullopt。 */
inline optional<ll> subset_partition_max(const vector<optional<ll>>& group_score){
    size_t size=group_score.size();if(!size || (size&(size-1)) || size>(size_t(1)<<20))throw invalid_argument("partition table must have size 2^n, n<=20");
    vector<optional<ll>> dp(size);dp[0]=0;
    for(size_t mask=1;mask<size;++mask){size_t anchor=mask&(~mask+1);
        for(size_t part=mask;part;part=(part-1)&mask)if((part&anchor) && group_score[part] && dp[mask^part])
            detail::maximize(dp[mask],detail::checked_add(*group_score[part],*dp[mask^part]));
    }return dp.back();
}
}
