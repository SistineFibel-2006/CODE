#pragma once
#include "../base.hpp"
#include "MillerRabin.hpp"
#include <stdexcept>

namespace xk::nt {
/// @brief Inverse modulo positive m; throws if gcd(a,m)!=1. m=1 returns 0.
/// 中文：求正模数 m 下的逆元；不互质则抛异常，m=1 返回 0。
inline ll inv_mod(ll a,ll m) {
    if(m<=0)throw invalid_argument("modulus must be positive");
    a%=m;if(a<0)a+=m;
    i128 r=m,s=a,x=0,y=1;
    while(s){i128 q=r/s; r-=q*s;swap(r,s);x-=q*y;swap(x,y);}
    if(r!=1)throw domain_error("modular inverse does not exist");
    x%=m;if(x<0)x+=m;return (ll)x;
}
/// @brief a^n mod m, for n>=0 and 1<=m<=LLONG_MAX; widened multiplication.
/// 中文：求 a^n mod m，要求 n>=0、1<=m<=LLONG_MAX，乘法使用 i128。
inline ll pow_mod(ll a,ll n,ll m) {
    if(n<0 || m<=0)throw invalid_argument("invalid modular power");
    a%=m;if(a<0)a+=m;ll result=1%m;
    while(n){if(n&1)result=(ll)((i128)result*a%m);a=(ll)((i128)a*a%m);n>>=1;}
    return result;
}
/** @brief Generalized CRT in O(k log M); {0,0} means inconsistent, empty input gives {0,1}.
 * 中文：广义 CRT，O(k log M)；无解返回 {0,0}，空输入返回 {0,1}。
 * @details Positive moduli required; throws overflow_error if the merged modulus exceeds LLONG_MAX.
 * 中文：模数须为正；合并模数超出 LLONG_MAX 时抛出 overflow_error。 */
inline pair<ll,ll> crt(const vector<ll>& residues,const vector<ll>& moduli) {
    if(residues.size()!=moduli.size())throw invalid_argument("CRT size mismatch");
    ll r=0,period=1;
    for(size_t i=0;i<residues.size();++i){
        ll m=moduli[i];if(m<=0)throw invalid_argument("CRT modulus must be positive");
        ll b=residues[i]%m;if(b<0)b+=m;
        ll g=std::gcd(period,m);i128 delta=(i128)b-r;
        if(delta%g)return {0,0};
        ll q=m/g;
        i128 combined=(i128)period*q;
        if(combined>numeric_limits<ll>::max())throw overflow_error("CRT modulus overflow");
        i128 t=q==1?0:(delta/g%q)*inv_mod(period/g,q)%q;
        i128 value=((i128)r+period*t)%combined;if(value<0)value+=combined;
        r=(ll)value;period=(ll)combined;
    }
    return {r,period};
}
/** @brief Exact sum floor((a*i+b)/m), 0<=i<n, using Euclidean descent, O(log m).
 * 中文：类欧几里得精确计算 0<=i<n 的 floor((a*i+b)/m) 之和，O(log m)。
 * @details 0<=n<2^32, 1<=m<2^32; signed ll a/b. Returns i128 without wrapping.
 * 中文：0<=n<2^32，1<=m<2^32；a/b 为有符号 ll，返回 i128，不回绕。 */
inline i128 floor_sum128(ll n,ll m,ll a,ll b) {
    if(n<0 || (unsigned long long)n>=(1ULL<<32) || m<=0 || (unsigned long long)m>=(1ULL<<32))
        throw invalid_argument("floor_sum domain: n<2^32, 0<m<2^32");
    i128 N=n,M=m,A=a,B=b,answer=0;
    auto floor_div=[](i128 x,i128 y){i128 q=x/y;if(x%y<0)--q;return q;};
    i128 qa=floor_div(A,M),qb=floor_div(B,M);
    answer+=qa*N*(N-1)/2+qb*N;A-=qa*M;B-=qb*M;
    while(true){
        answer+=(A/M)*N*(N-1)/2+(B/M)*N;A%=M;B%=M;
        i128 top=A*N+B;if(top<M)break;
        N=top/M;B=top%M;swap(A,M);
    }
    return answer;
}
/// @brief Checked ll floor sum; use floor_sum128 when the exact answer may exceed ll.
/// 中文：返回 ll 的类欧几里得；结果溢出抛异常，大结果请用 floor_sum128。
inline ll floor_sum(ll n,ll m,ll a,ll b) {
    i128 value=floor_sum128(n,m,a,b);
    if(value<numeric_limits<ll>::min() || value>numeric_limits<ll>::max())throw overflow_error("floor_sum overflow");
    return (ll)value;
}
/** @brief Linear sieve for primes, smallest prime factors, Euler phi and Mobius mu; O(n).
 * 中文：线性筛，同时求质数、最小质因子、欧拉函数 phi 与莫比乌斯函数 mu，O(n)。
 * @details Arrays cover [0,n]. phi[1]=mu[1]=1; index 0 has no arithmetic meaning.
 * 中文：数组覆盖 [0,n]；phi[1]=mu[1]=1，下标 0 不代表数论函数值。 */
struct LinearSieve {
    vector<int> primes, spf, phi, mu;
    explicit LinearSieve(int n) {
        if(n<0)throw invalid_argument("negative sieve limit");
        spf.resize(n+1);phi.resize(n+1);mu.resize(n+1);
        if(n>=1)phi[1]=mu[1]=1;
        for(int i=2;i<=n;++i){
            if(!spf[i]){spf[i]=i;primes.push_back(i);phi[i]=i-1;mu[i]=-1;}
            for(int p:primes){
                if(p>n/i)break;
                int v=i*p;spf[v]=p;
                if(i%p==0){phi[v]=phi[i]*p;mu[v]=0;break;}
                phi[v]=phi[i]*(p-1);mu[v]=-mu[i];
            }
        }
    }
    /// @brief Factors 1<=x<=limit in O(log x), returning {prime, exponent}.
    /// 中文：分解筛范围内的正整数 x，返回 {质因数, 指数}，O(log x)。
    vector<pair<int,int>> factorize(int x) const {
        if(x<1 || x>=(int)spf.size())throw out_of_range("factorize outside sieve");
        vector<pair<int,int>> result;
        while(x>1){int p=spf[x],e=0;do{x/=p;++e;}while(x%p==0);result.emplace_back(p,e);}
        return result;
    }
};
/// @brief Trial division for positive signed 64-bit n, O(sqrt(n)); use a sieve for many small queries.
/// 中文：试除分解正的 64 位有符号整数，O(sqrt(n))；大量小整数查询请使用筛。
inline vector<pair<ll,int>> trial_factorize(ll n) {
    if(n<1)throw invalid_argument("n must be positive");
    vector<pair<ll,int>> result;
    for(ll p=2;p<=n/p;p+=(p==2?1:2))if(n%p==0){
        int e=0;do{n/=p;++e;}while(n%p==0);result.emplace_back(p,e);
    }
    if(n>1)result.emplace_back(n,1);return result;
}
/// @brief Euler phi of a positive integer using trial factorization, O(sqrt(n)).
/// 中文：通过试除分解计算正整数的欧拉函数，O(sqrt(n))。
inline ll euler_phi(ll n) {
    auto factors=trial_factorize(n);ll result=n;
    for(auto [p,e]:factors)result=result/p*(p-1);return result;
}
/// @brief Exponent of prime p in n!; n>=0 and p must be prime.
/// 中文：计算质数 p 在 n! 中的指数；要求 n>=0 且 p 为质数。
inline ll factorial_valuation(ll n,ll p) {
    if(n<0 || p<2)throw invalid_argument("invalid factorial valuation");
    ll result=0;while(n){n/=p;result+=n;}return result;
}
/** @brief Solves a*x=b (mod m); returns {smallest residue, period}, or {0,0} if impossible.
 * 中文：求解 a*x=b (mod m)，返回 {最小非负解, 周期}，无解返回 {0,0}。
 * @details m>0; all solutions are residue+k*period. Products use i128.
 * 中文：要求 m>0；所有解为 residue+k*period，乘法使用 i128。 */
inline pair<ll,ll> linear_congruence(ll a,ll b,ll m) {
    if(m<=0)throw invalid_argument("modulus must be positive");
    a%=m;if(a<0)a+=m;b%=m;if(b<0)b+=m;
    ll d=std::gcd(a,m);if(b%d)return {0,0};
    ll period=m/d;if(period==1)return {0,1};
    return {(ll)((i128)inv_mod(a/d,period)*(b/d)%period),period};
}
/** @brief Divisor zeta transform: result[n]=sum(input[d], d|n), O(N log N).
 * 中文：约数 zeta 变换，result[n]=sum(input[d], d|n)，O(N log N)。
 * @details Index 0 is ignored and copied unchanged. Works with dynamic_modint and composite moduli.
 * 中文：下标 0 不参与运算且保持原值，支持 dynamic_modint 与合数模数。 */
template<class T> vector<T> divisor_zeta(const vector<T>& input) {
    auto result=input;int n=(int)input.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)result[k]+=input[d];return result;
}
/// @brief Inverse divisor transform, O(N log N), without division.
/// 中文：约数 zeta 的逆变换，O(N log N)，不使用除法。
template<class T> vector<T> divisor_mobius(vector<T> values) {
    int n=(int)values.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)values[k]-=values[d];return values;
}
/// @brief Multiples zeta: result[d]=sum(input[k], d|k), O(N log N), ignoring index 0.
/// 中文：倍数 zeta 变换，result[d]=sum(input[k], d|k)，O(N log N)，忽略下标 0。
template<class T> vector<T> multiple_zeta(const vector<T>& input) {
    auto result=input;int n=(int)input.size()-1;
    for(int d=1;d<=n;++d)for(ll k=2LL*d;k<=n;k+=d)result[d]+=input[k];return result;
}
/// @brief Inverse multiples transform, O(N log N), without division.
/// 中文：倍数 zeta 的逆变换，O(N log N)，不使用除法。
template<class T> vector<T> multiple_mobius(vector<T> values) {
    int n=(int)values.size()-1;
    for(int d=n;d>=1;--d)for(ll k=2LL*d;k<=n;k+=d)values[d]-=values[k];return values;
}
} // namespace xk::nt
