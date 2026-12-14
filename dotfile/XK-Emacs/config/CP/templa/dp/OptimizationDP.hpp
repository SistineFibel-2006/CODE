#pragma once
#include "DPCommon.hpp"
#include <deque>

namespace xk::dp {
/** @brief Maximum-weight increasing subsequence, O(n log n); strict=false allows equal keys.
 * 中文：最大权递增子序列，O(n log n)，strict=false 允许相等；使用离散化和前缀最大值树状数组。
 * @details Empty subsequence (value 0) is allowed unless require_nonempty=true. Unreachable result is nullopt.
 * 中文：默认允许空子序列（值为 0）；require_nonempty=true 时必须选至少一个，空输入返回 nullopt。
 * Negative weights allowed; keys support strict ordering, value sums must fit ll.
 * 中文：权值可负，关键字须可严格比较，权值和须能放入 ll。 */
template<class Keys,class Weights>
optional<ll> weighted_lis_max(const Keys& keys,const Weights& weights,bool strict=true,bool require_nonempty=false){
    if(keys.size()!=weights.size())throw invalid_argument("weighted LIS size mismatch");
    using T=decay_t<decltype(keys[0])>;vector<T> sorted(begin(keys),end(keys));sort(sorted.begin(),sorted.end());sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());
    vector<optional<ll>> bit(sorted.size()+1);optional<ll> answer;if(!require_nonempty)answer=0;
    for(size_t i=0;i<keys.size();++i){int rank=lower_bound(sorted.begin(),sorted.end(),keys[i])-sorted.begin();ll best=0;
        for(int p=rank+(!strict);p>0;p-=p&-p)if(bit[p])best=max(best,*bit[p]);
        ll value=detail::checked_add(best,(ll)weights[i]);detail::maximize(answer,value);
        for(int p=rank+1;p<(int)bit.size();p+=p&-p)detail::maximize(bit[p],value);
    }return answer;
}
/** @brief dp[0]=0; dp[i]=cost[i-1]+min(dp[j], max(0,i-width)<=j<i), O(n) time/space.
 * 中文：dp[0]=0，dp[i]=cost[i-1]+min(dp[j], max(0,i-width)<=j<i)，单调队列 O(n) 时间/空间。
 * @details Returns n+1 values; width>0, signed costs supported, overflow throws. This requires a predecessor-only additive term.
 * 中文：返回 n+1 项，width>0，支持负代价；仅适用于上述可分离且窗口滑动的转移，溢出抛异常。 */
inline vector<ll> sliding_window_min_dp(const vector<ll>& cost,int width){
    if(width<=0)throw invalid_argument("DP window must be positive");vector<ll> dp(cost.size()+1);deque<int> candidates{0};
    for(int i=1;i<(int)dp.size();++i){while(candidates.front()<i-width)candidates.pop_front();dp[i]=detail::checked_add(dp[candidates.front()],cost[i-1]);
        while(!candidates.empty() && dp[candidates.back()]>=dp[i])candidates.pop_back();candidates.push_back(i);}
    return dp;
}
}
