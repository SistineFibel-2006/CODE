#pragma once
#include "../base.hpp"

/** @brief Suffix array by radix-sorted doubling, plus Kasai LCP: O(n log n) time, O(n) space.
 * 中文：基数排序倍增后缀数组与 Kasai LCP，时间 O(n log n)，空间 O(n)。
 * @details Zero-based sa excludes the empty suffix; lcp[i] compares sa[i] and sa[i+1].
 * 中文：sa 从 0 开始且不含空后缀；lcp[i] 对应 sa[i] 与 sa[i+1]。
 * All unsigned byte values are supported, including embedded zero; empty input returns two empty arrays.
 * 中文：支持所有无符号字节及内嵌零；空输入返回两个空数组。 */
inline pair<vector<ll>,vector<ll>> SA(const string& s) {
    ll n=(ll)s.size();
    if(!n)return {{},{}};
    vector<ll> sa(n),rank(n),next(n),work(n);
    iota(sa.begin(),sa.end(),0LL);
    for(ll i=0;i<n;++i)rank[i]=(unsigned char)s[i];
    ll classes=256;
    for(ll width=1;;width*=2){
        auto counting_sort=[&](bool second){
            vector<ll> count(classes+1);
            auto key=[&](ll i){return second?(i+width<n?rank[i+width]+1:0):rank[i]+1;};
            for(ll i:sa)++count[key(i)];
            ll offset=0;
            for(auto& c:count){ll old=c;c=offset;offset+=old;}
            for(ll i:sa)work[count[key(i)]++]=i;
            sa.swap(work);
        };
        counting_sort(true);counting_sort(false);
        next[sa[0]]=0;classes=1;
        for(ll j=1;j<n;++j){
            ll a=sa[j-1],b=sa[j];
            if(rank[a]!=rank[b] || (a+width<n?rank[a+width]:-1)!=(b+width<n?rank[b+width]:-1))++classes;
            next[b]=classes-1;
        }
        rank.swap(next);
        if(classes==n)break;
    }
    vector<ll> lcp(n-1);ll common=0;
    for(ll i=0;i<n;++i){
        ll r=rank[i];
        if(r==n-1){common=0;continue;}
        ll j=sa[r+1];
        while(i+common<n && j+common<n && s[i+common]==s[j+common])++common;
        lcp[r]=common;if(common)--common;
    }
    return {sa,lcp};
}
