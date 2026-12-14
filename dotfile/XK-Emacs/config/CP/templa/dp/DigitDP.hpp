#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
/** @brief Counts accepted integers in [0,bound] with a finite-state decimal digit DP.
 * 中文：有限状态十进制数位 DP，统计闭区间 [0,bound] 内被接受的整数。
 * @details transition(pos,state,digit,started,next_started) returns next state or -1 to reject.
 * 中文：transition(位置,状态,数字,之前已开始,之后已开始) 返回新状态，-1 表示拒绝；位置从 0 开始。
 * Leading-zero transitions ARE called; accept(state,started) decides final acceptance, including zero.
 * 中文：前导零也会调用转移；accept(状态,是否已开始) 决定最终合法性，数字 0 的 started=false。
 * O(length*states*10) time, O(states) space; callbacks must be O(1), Count supports addition and equality.
 * 中文：回调 O(1) 时，时间 O(位数*状态数*10)、空间 O(状态数)，Count 需加法和相等比较；bound 可有前导零。 */
template<class Count,class Transition,class Accept>
Count digit_dp_count(const string& bound,int states,int initial,Transition transition,Accept accept){
    if(bound.empty() || states<=0 || initial<0 || initial>=states)throw invalid_argument("invalid digit DP parameters");
    for(char c:bound)if(c<'0' || c>'9')throw invalid_argument("bound must be nonnegative decimal");
    using Cell=array<array<Count,2>,2>;vector<Cell> dp(states);dp[initial][1][0]=Count(1);
    for(int pos=0;pos<(int)bound.size();++pos){vector<Cell> next(states);int limit=bound[pos]-'0';
        for(int s=0;s<states;++s)for(int tight=0;tight<2;++tight)for(int started=0;started<2;++started){
            if(dp[s][tight][started]==Count(0))continue;
            for(int digit=0;digit<=(tight?limit:9);++digit){bool ns=started || digit!=0;
                int t=transition(pos,s,digit,(bool)started,ns);if(t==-1)continue;
                if(t<0 || t>=states)throw out_of_range("digit DP transition state");
                next[t][tight && digit==limit][ns]+=dp[s][tight][started];}}
        dp.swap(next);
    }
    Count result{};for(int s=0;s<states;++s)for(int tight=0;tight<2;++tight)for(int started=0;started<2;++started)
        if(accept(s,(bool)started))result+=dp[s][tight][started];return result;
}
/// @brief Counts positive x<=bound with digit sum divisible by divisor; optionally includes zero.
/// 中文：统计 1<=x<=bound 且数位和能被 divisor 整除的个数，include_zero=true 可包含 0。
template<class Count> Count digit_sum_divisible_count(const string& bound,int divisor,bool include_zero=false){
    if(divisor<=0)throw invalid_argument("divisor must be positive");
    return digit_dp_count<Count>(bound,divisor,0,[&](int,int s,int d,bool,bool){return (s+d)%divisor;},
        [&](int s,bool started){return s==0 && (started || include_zero);});
}
}
