#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief Optimal score difference (current player minus opponent) when taking either endpoint.
 * 中文：每次取序列一端、双方最优时，先手总分减后手总分。
 * @details dp[l,r)=max(a[l]-dp[l+1,r),a[r-1]-dp[l,r-1)); O(n^2) time/O(n) space.
 * 中文：dp[l,r)=max(a[l]-dp[l+1,r),a[r-1]-dp[l,r-1))，O(n²) 时间/O(n) 空间，空串返回 0。
 * Signed ll values allowed; every intermediate difference must fit ll.
 * 中文：支持有符号 ll，差值中间结果须能放入 ll，否则抛异常。 */
inline ll deque_game_difference(const vector<ll>& a){
    int n=a.size();vector<ll> dp(n+1);
    auto subtract=[](ll x,ll y){i128 v=(i128)x-y;if(v<numeric_limits<ll>::min() || v>numeric_limits<ll>::max())throw overflow_error("deque DP overflow");return (ll)v;};
    for(int length=1;length<=n;++length)for(int l=0;l+length<=n;++l){int r=l+length;dp[l]=max(subtract(a[l],dp[l+1]),subtract(a[r-1],dp[l]));}
    return dp[0];
}
/** @brief Minimum total cost of merging adjacent piles; merging costs the combined sum.
 * 中文：相邻石子合并最小总成本，每次代价为合并后的重量之和。
 * @details Nonnegative weights; Knuth optimization O(n^2) time/space, using half-open intervals [l,r).
 * 中文：重量须非负，Knuth 优化 O(n²) 时间/空间，内部统一 [l,r)；空/单堆成本为 0。
 * General interval/Knuth callbacks remain available in math/区间DP.hpp (inclusive endpoints).
 * 中文：通用 cost 回调版本仍在 math/区间DP.hpp（闭区间），本函数仅针对非负石子合并。 */
inline ll adjacent_merge_cost(const vector<ll>& weights){
    int n=weights.size();vector<ll> prefix(n+1);
    for(int i=0;i<n;++i){if(weights[i]<0)throw invalid_argument("Knuth pile weights must be nonnegative");prefix[i+1]=detail::checked_add(prefix[i],weights[i]);}
    vector<vector<ll>> dp(n+1,vector<ll>(n+1));vector<vector<int>> opt(n+1,vector<int>(n+1));
    for(int i=0;i<n;++i)opt[i][i+1]=i+1;
    for(int length=2;length<=n;++length)for(int l=0;l+length<=n;++l){int r=l+length;
        int low=max(l+1,opt[l][r-1]),high=min(r-1,opt[l+1][r]);optional<ll> best;
        for(int k=low;k<=high;++k){ll value=detail::checked_add(dp[l][k],dp[k][r]);if(!best || value<*best){best=value;opt[l][r]=k;}}
        dp[l][r]=detail::checked_add(*best,prefix[r]-prefix[l]);
    }return dp[0][n];
}
}
