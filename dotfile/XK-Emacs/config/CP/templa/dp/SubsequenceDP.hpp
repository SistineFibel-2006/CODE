#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief One LIS as zero-based original indices, O(n log n); strict=true by default.
 * 中文：返回一条 LIS 的原序列下标，从 0 开始，O(n log n)；strict=true 严格递增，false 不下降。
 * @details Supports random-access sequences; empty input returns empty. T must have strict ordering.
 * 中文：接受可随机访问序列；空输入返回空；元素比较须满足严格弱序。 */
template<class Range> vector<int> lis_indices(const Range& a,bool strict=true){
    using T=decay_t<decltype(a[0])>;vector<T> tails;vector<int> last,parent(a.size(),-1);
    for(int i=0;i<(int)a.size();++i){int p=(strict?lower_bound(tails.begin(),tails.end(),a[i]):upper_bound(tails.begin(),tails.end(),a[i]))-tails.begin();
        if(p)parent[i]=last[p-1];if(p==(int)tails.size()){tails.push_back(a[i]);last.push_back(i);}else{tails[p]=a[i];last[p]=i;}}
    vector<int> result;if(last.empty())return result;
    for(int i=last.back();i!=-1;i=parent[i])result.push_back(i);reverse(result.begin(),result.end());return result;
}
/** @brief Counts distinct value-subsequences, O(n log alphabet); empty sequence excluded by default.
 * 中文：按元素内容去重的不同子序列计数，O(n log 字母表大小)，默认不含空序列。
 * @details Count uses +,- only; symbols must be orderable. Include_empty=true counts the empty subsequence.
 * 中文：Count 仅需加减，元素须可比较大小；include_empty=true 时包含空序列。 */
template<class Count,class Range> Count distinct_subsequence_count(const Range& a,bool include_empty=false){
    using T=decay_t<decltype(*begin(a))>;map<T,Count> ending;Count total=1;
    for(const auto& x:a){Count old=ending[x];ending[x]=total;total+=total-old;}
    return include_empty?total:total-Count(1);
}
/** @brief Counts index selections forming pattern, O(text length*pattern length), O(pattern length) space.
 * 中文：统计按下标选出 pattern 的方案数，O(文本长*模式长) 时间、O(模式长) 空间；重复内容的不同下标分别计数。
 * @details Empty pattern has exactly one match. Descending updates prevent reusing a text element.
 * 中文：空模式恰有一种选法，倒序更新避免重复使用同一个文本元素。 */
template<class Count,class Text,class Pattern> Count matching_subsequence_count(const Text& text,const Pattern& pattern){
    vector<Count> ways(pattern.size()+1);ways[0]=1;
    for(const auto& x:text)for(int j=(int)pattern.size()-1;j>=0;--j)if(x==pattern[j])ways[j+1]+=ways[j];return ways.back();
}
/// @brief LCS length, O(n*m) time and O(m) space. / 最长公共子序列长度，O(n*m) 时间、O(m) 空间。
template<class A,class B> int lcs_length(const A& a,const B& b){
    vector<int> dp(b.size()+1);
    for(const auto& x:a){int diagonal=0;for(size_t j=0;j<b.size();++j){int old=dp[j+1];dp[j+1]=x==b[j]?diagonal+1:max(dp[j],old);diagonal=old;}}
    return dp.back();
}
}
