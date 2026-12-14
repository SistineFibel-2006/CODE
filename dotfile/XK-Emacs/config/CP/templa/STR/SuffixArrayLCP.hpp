#pragma once
#include "SuffixArray.hpp"
#include <stdexcept>

/** @brief Suffix-array LCP queries using a sparse table; O(n log n) build/space, O(1) per query.
 * 中文：用后缀数组与稀疏表查询 LCP；构建与空间 O(n log n)，每次查询 O(1)。
 * @details All positions/ranks are zero-based; substring ranges are half-open. Supports arbitrary bytes.
 * 中文：位置及排名均从 0 开始；子串区间采用左闭右开，支持任意字节。
 * Position n may denote the empty suffix in queries, but is not stored in sa/rank.
 * 中文：查询时允许位置 n 表示空后缀，但 sa/rank 数组不存储空后缀。 */
class SuffixArrayLCP {
    string text;
    vector<int> lg;
    vector<vector<ll>> sparse;
    void position(ll p) const {if(p<0 || p>(ll)text.size())throw out_of_range("invalid suffix position");}
    void interval(ll l,ll r) const {position(l);position(r);if(l>r)throw invalid_argument("reversed substring");}
public:
    /// Suffix starting positions in lexicographic order; excludes empty suffix. / 按字典序排列的后缀起点，不含空后缀。
    vector<ll> sa;
    /// lcp[i] compares suffixes sa[i] and sa[i+1]. / lcp[i] 是相邻后缀 sa[i] 与 sa[i+1] 的最长公共前缀长度。
    vector<ll> lcp;
    /// rank[i] is the zero-based rank of suffix i. / rank[i] 为后缀 i 从 0 开始的排名。
    vector<ll> rank;
    /// @brief Constructs the suffix array, ranks and RMQ table from the given text.
    /// 中文：从给定文本构造后缀数组、排名与 RMQ 表。
    explicit SuffixArrayLCP(const string& s):text(s) {
        auto arrays=SA(s);sa=std::move(arrays.first);lcp=std::move(arrays.second);
        rank.resize(s.size());for(ll i=0;i<(ll)sa.size();++i)rank[sa[i]]=i;
        int m=(int)lcp.size();lg.assign(m+1,0);for(int i=2;i<=m;++i)lg[i]=lg[i/2]+1;
        if(!m)return;
        sparse.push_back(lcp);
        for(int k=1;k<=lg[m];++k){
            int length=1<<k,half=length>>1;sparse.emplace_back(m-length+1);
            for(int i=0;i+length<=m;++i)sparse[k][i]=min(sparse[k-1][i],sparse[k-1][i+half]);
        }
    }
    /// @brief LCP of suffixes starting at i and j; i==j returns n-i, empty suffix returns zero.
    /// 中文：求从 i 和 j 开始的后缀的 LCP；i==j 返回 n-i，空后缀返回 0。
    ll suffix_lcp(ll i,ll j) const {
        position(i);position(j);ll n=(ll)text.size();if(i==j)return n-i;if(i==n || j==n)return 0;
        ll a=rank[i],b=rank[j];if(a>b)swap(a,b);int k=lg[b-a];
        return min(sparse[k][a],sparse[k][b-(1LL<<k)]);
    }
    /// @brief LCP of text[l1,r1) and text[l2,r2), O(1).
    /// 中文：求 text[l1,r1) 和 text[l2,r2) 的 LCP，O(1)。
    ll substring_lcp(ll l1,ll r1,ll l2,ll r2) const {
        interval(l1,r1);interval(l2,r2);return min({r1-l1,r2-l2,suffix_lcp(l1,l2)});
    }
    /// @brief Lexicographic comparison of two half-open substrings by unsigned bytes; returns -1/0/+1.
    /// 中文：按无符号字节比较两个左闭右开子串的字典序，返回 -1/0/+1。
    int compare(ll l1,ll r1,ll l2,ll r2) const {
        ll common=substring_lcp(l1,r1,l2,r2),n1=r1-l1,n2=r2-l2;
        if(common==min(n1,n2))return (n1>n2)-(n1<n2);
        unsigned char a=text[l1+common],b=text[l2+common];return (a>b)-(a<b);
    }
};
