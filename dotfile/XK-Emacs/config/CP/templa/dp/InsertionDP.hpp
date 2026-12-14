#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief Counts permutations of 0..n-1 satisfying adjacent '<'/'>' signs, n=signs.size()+1.
 * 中文：统计满足相邻大小关系的 0..n-1 排列数，n=signs.size()+1，字符仅可为 '<' 或 '>'。
 * @details dp[j] counts prefixes whose last element has zero-based rank j; prefix sums give O(n^2) time/O(n) space.
 * 中文：dp[j] 表示末尾元素排名为 j 的前缀方案数，排名从 0 开始；前缀和优化为 O(n²) 时间/O(n) 空间。
 * Empty signs describe one element and return 1. Count supports + and -; composite-modulus modints work.
 * 中文：空条件表示单元素排列，答案为 1；Count 支持加减即可，允许合数模数。 */
template<class Count> Count inequality_permutation_count(const string& signs){
    vector<Count> ways(1,Count(1));
    for(char sign:signs){
        if(sign!='<' && sign!='>')throw invalid_argument("expected permutation inequality");
        int length=ways.size();vector<Count> prefix(length+1),next(length+1);
        for(int j=0;j<length;++j)prefix[j+1]=prefix[j]+ways[j];
        for(int rank=0;rank<=length;++rank)next[rank]=sign=='<'?prefix[rank]:prefix[length]-prefix[rank];
        ways.swap(next);
    }
    Count result{};for(const auto& value:ways)result+=value;return result;
}
/** @brief Counts permutations by inserting distinct labels in increasing order and tracking visible blocks.
 * 中文：按标签从小到大插入互异元素，以已出现连续块数为状态统计排列数。
 * @details allow(placed,blocks,joined) filters each new state: placed in [1,n], joined=0/1/2 old blocks touched.
 * 中文：allow(已放个数,新块数,连接旧块数) 过滤转移；placed 为 1..n，joined 为 0/1/2。
 * From j old blocks, multiplicities are j+1, 2*j, j-1; respectively create, extend, merge blocks.
 * 中文：旧块数 j 时，独立成块/接一块/并两块的选择数分别为 j+1、2j、j-1。
 * O(n^2) time/O(n) space; remaining labels must suffice to join all blocks. Empty permutation returns 1.
 * 中文：O(n²) 时间/O(n) 空间；剩余元素须足够连接所有块，空排列返回 1。过滤条件须只依赖所保留的状态。 */
template<class Count,class Allow>
Count insertion_component_count(int n,Allow allow){
    if(n<0)throw invalid_argument("negative permutation size");if(!n)return Count(1);
    vector<Count> ways(n+1);ways[0]=Count(1);
    for(int placed=1;placed<=n;++placed){vector<Count> next(n+1);
        for(int j=0;j<placed;++j)for(int joined=0;joined<=2;++joined){
            if(joined>j)continue;int blocks=j+1-joined;
            if(blocks<1 || blocks>n-placed+1)continue;
            ll choices=joined==0?j+1:(joined==1?2LL*j:j-1);
            if(allow(placed,blocks,joined))next[blocks]+=ways[j]*Count(choices);
        }ways.swap(next);
    }return ways[1];
}
}
