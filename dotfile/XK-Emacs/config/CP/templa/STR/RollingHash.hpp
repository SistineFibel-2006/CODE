#pragma once
#include "../base.hpp"

/** @brief Randomized rolling hash modulo 2^61-1; O(1) get and O(log length) LCP.
 * 中文：模 2^61-1 的随机滚动哈希；get 为 O(1)，LCP 为 O(log length)。
 * @details Half-open ranges, all byte values supported; all instances share the same base.
 * 中文：使用左闭右开区间，支持所有字节值；各实例共用同一基数。
 * Equality is probabilistic: compare lengths too, and verify content if collisions are unacceptable.
 * 中文：哈希相等属于概率判定，比较子串时还须比较长度；不能接受碰撞时应核对原文。 */
struct RollingHash {
    static constexpr ull mod=(1ULL<<61)-1;
    static inline const ull base=[] {
        mt19937_64 rng((ull)chrono::steady_clock::now().time_since_epoch().count() ^ (ull)random_device{}());
        return uniform_int_distribution<ull>(257,mod-2)(rng);
    }();
    vector<ull> hashed,power;
    static constexpr ull mask(ll bits){return (1ULL<<bits)-1;}
    static ull mul(ull a,ull b) {
        __uint128_t product=(__uint128_t)a*b;
        ull result=(ull)(product>>61)+(ull)(product&mod);
        return result>=mod?result-mod:result;
    }
    /// @brief O(n) preprocessing; an empty string creates a usable empty hash.
    /// 中文：O(n) 预处理，空串会生成可继续追加的空哈希。
    explicit RollingHash(const string& s="") :hashed(1,0),power(1,1) {connect(s);}
    /// @brief Hash of [l,r), requiring 0<=l<=r<=size; O(1).
    /// 中文：返回 [l,r) 的哈希，要求 0<=l<=r<=串长，O(1)。
    ull get(ll l,ll r) const {
        assert(0<=l && l<=r && r<(ll)hashed.size());
        ull result=hashed[r]+mod-mul(hashed[l],power[r-l]);return result>=mod?result-mod:result;
    }
    /** @brief Concatenates hashes; h2len is the second string's length.
     * 中文：拼接两个哈希，h2len 是第二个字符串的长度。
     * @details O(1) if its power is cached, otherwise O(log h2len); inputs must use this class's base/modulus.
     * 中文：幂已缓存时 O(1)，否则 O(log h2len)；两个输入必须使用本类的基数和模数。 */
    ull connect(ull h1,ull h2,ll h2len) const {
        assert(h2len>=0);ull factor=1;
        if(h2len<(ll)power.size())factor=power[h2len];
        else {ull p=base;for(ll k=h2len;k;k>>=1,p=mul(p,p))if(k&1)factor=mul(factor,p);}
        ull result=mul(h1,factor)+h2;return result>=mod?result-mod:result;
    }
    /// @brief Appends bytes in amortized O(s.size()); old prefix hashes remain valid.
    /// 中文：以摊还 O(s.size()) 追加字节，已有前缀哈希保持有效。
    void connect(const string& s) {
        for(unsigned char c:s){
            power.push_back(mul(power.back(),base));
            ull value=mul(hashed.back(),base)+(ull)c+1;
            hashed.push_back(value>=mod?value-mod:value);
        }
    }
    /// @brief LCP of two half-open substrings in O(log(min(length1,length2)+1)).
    /// 中文：O(log(min(长度1,长度2)+1)) 求两个左闭右开子串的最长公共前缀。
    ll LCP(const RollingHash& other,ll l1,ll r1,ll l2,ll r2) const {
        assert(0<=l1 && l1<=r1 && r1<(ll)hashed.size());
        assert(0<=l2 && l2<=r2 && r2<(ll)other.hashed.size());
        ll low=0,high=min(r1-l1,r2-l2)+1;
        while(high-low>1){ll mid=(low+high)/2;if(get(l1,l1+mid)==other.get(l2,l2+mid))low=mid;else high=mid;}
        return low;
    }
};
