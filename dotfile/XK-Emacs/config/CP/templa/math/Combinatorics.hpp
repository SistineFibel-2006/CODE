#pragma once
#include "NumberTheory.hpp"

namespace xk {
/** @brief Factorial combinatorics with an explicit modint type; O(N) preprocessing, O(1) C/P queries.
 * 中文：显式指定 modint 类型的阶乘组合数表；O(N) 预处理，O(1) 查询组合数/排列数。
 * @details Set the dynamic modulus BEFORE construction. N! must be invertible; for prime p require N<p.
 * 中文：构造前设置动态模数。要求 N! 可逆；质数模 p 时要求 N<p。
 * Changing the modulus invalidates the table and queries throw; reconstruct it after set_mod.
 * 中文：修改模数会使表失效，查询会抛异常；set_mod 后请重新构造。 */
template<class Mint> class Combinatorics {
    ll modulus;
    vector<Mint> fact_, ifact_;
    void check() const {if((ll)Mint::mod()!=modulus)throw logic_error("modulus changed: rebuild Combinatorics");}
    void range(int n) const {check();if(n<0 || n>=(int)fact_.size())throw out_of_range("factorial table limit");}
public:
    explicit Combinatorics(int n):modulus(Mint::mod()) {
        if(n<0)throw invalid_argument("negative factorial limit");
        fact_.assign(n+1,Mint(1));ifact_.resize(n+1);
        for(int i=1;i<=n;++i)fact_[i]=fact_[i-1]*Mint(i);
        if(std::gcd((ll)fact_[n].val(),modulus)!=1)throw domain_error("N! is not invertible; use binomial_any_mod or Pascal");
        ifact_[n]=fact_[n].inv();for(int i=n;i;--i)ifact_[i-1]=ifact_[i]*Mint(i);
    }
    /// @brief n! in the precomputed range. / 中文：返回预处理范围内的 n!。
    Mint factorial(int n) const {range(n);return fact_[n];}
    /// @brief 1/n! in the precomputed range. / 中文：返回预处理范围内的逆阶乘。
    Mint inverse_factorial(int n) const {range(n);return ifact_[n];}
    /// @brief C(n,k); invalid combinatorial arguments give zero, exceeding the table throws.
    /// 中文：组合数 C(n,k)；组合意义上非法的参数返回 0，超出表大小抛异常。
    Mint C(int n,int k) const {check();if(n<0 || k<0 || k>n)return Mint(0);range(n);return fact_[n]*ifact_[k]*ifact_[n-k];}
    /// @brief Ordered selections n!/(n-k)!. / 中文：排列数 n!/(n-k)!。
    Mint P(int n,int k) const {check();if(n<0 || k<0 || k>n)return Mint(0);range(n);return fact_[n]*ifact_[n-k];}
    /// @brief r identical balls in boxes distinct boxes, allowing empty boxes; H(0,0)=1.
    /// 中文：r 个相同球放入 boxes 个不同盒子，允许空盒，H(0,0)=1。
    Mint H(int boxes,int r) const {
        check();if(boxes<0 || r<0)return Mint(0);if(boxes==0)return Mint(r==0);
        ll n=(ll)boxes+r-1;if(n>=(ll)fact_.size())throw out_of_range("H exceeds factorial table");return C((int)n,r);
    }
    /// @brief Multinomial coefficient for nonnegative group sizes; their total must fit the table.
    /// 中文：非负组大小对应的多项式系数，组大小之和须在表内。
    Mint multinomial(const vector<int>& groups) const {
        check();ll total=0;Mint result=1;
        for(int count:groups){if(count<0)return Mint(0);total+=count;if(total>=(ll)fact_.size())throw out_of_range("multinomial table limit");result*=ifact_[count];}
        return fact_[total]*result;
    }
    /// @brief Catalan(n)=C(2n,n)-C(2n,n+1); table must reach 2n.
    /// 中文：卡特兰数 C(2n,n)-C(2n,n+1)，表须覆盖 2n。
    Mint catalan(int n) const {check();if(n<0)return Mint(0);if(2LL*n>=(ll)fact_.size())throw out_of_range("Catalan table limit");return C(2*n,n)-C(2*n,n+1);}
    /** @brief Lucas theorem for PRIME modulus p; requires a table covering [0,p-1].
     * 中文：Lucas 定理，要求模数 p 为质数且阶乘表覆盖 [0,p-1]。
     * @details O(log_p n); do not allocate a full table for a large prime such as 1e9+7.
     * 中文：查询 O(log_p n)；不要为 1e9+7 等大质数分配整张表。 */
    Mint lucas(uint64_t n,uint64_t k) const {
        check();if(modulus<2 || (ll)fact_.size()<modulus)throw domain_error("Lucas needs a small prime and full table");
        Mint result=1;while(n || k){result*=C(n%modulus,k%modulus);n/=modulus;k/=modulus;}return result;
    }
};
/** @brief Pascal row C(n,0..n), O(n^2) time and O(n) space; no division, arbitrary modulus.
 * 中文：杨辉三角第 n 行 C(n,0..n)，O(n^2) 时间、O(n) 空间；无除法，支持任意模数。 */
template<class Mint> vector<Mint> binomial_row(int n) {
    if(n<0)throw invalid_argument("negative row");vector<Mint> row(n+1);row[0]=1;
    for(int i=1;i<=n;++i)for(int j=i;j>=1;--j)row[j]+=row[j-1];return row;
}
/** @brief One C(n,k) modulo ANY positive modulus via prime exponents; O(n) sieve and O(n) memory.
 * 中文：通过质因数指数求任意正模数下的单个 C(n,k)；O(n) 筛与 O(n) 内存。
 * @details No inverses; n can exceed the modulus. Suitable for moderate n, not 64-bit huge n.
 * 中文：无逆元，n 可以超过模数；适合中等规模 n，不适合 64 位超大 n。 */
template<class Mint> Mint binomial_any_mod(int n,int k) {
    if(n<0 || k<0 || k>n)return Mint(0);nt::LinearSieve sieve(n);Mint result=1;
    for(int p:sieve.primes){ll e=nt::factorial_valuation(n,p)-nt::factorial_valuation(k,p)-nt::factorial_valuation(n-k,p);result*=Mint(p).pow(e);}
    return result;
}
} // namespace xk
