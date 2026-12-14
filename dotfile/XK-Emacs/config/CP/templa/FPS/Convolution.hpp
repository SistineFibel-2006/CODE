#pragma once
#include "../math/ModInt.hpp"

namespace xk {
namespace convolution_detail {
inline bool prime32(int p){if(p==998244353 || p==167772161 || p==469762049 || p==1224736769)return true;if(p<2)return false;for(ll d=2;d*d<=p;++d)if(p%d==0)return false;return true;}
inline int primitive_root(int p){
    if(p==2)return 1;
    if(p==998244353 || p==167772161 || p==469762049 || p==1224736769)return 3;
    vector<int> factors;int x=p-1;
    for(int d=2;(ll)d*d<=x;++d)if(x%d==0){factors.push_back(d);while(x%d==0)x/=d;}
    if(x>1)factors.push_back(x);
    for(int g=2;g<p;++g){bool good=true;for(int q:factors)if(nt::pow_mod(g,(p-1)/q,p)==1){good=false;break;}if(good)return g;}
    throw invalid_argument("no primitive root");
}
}
/** @brief In-place radix-2 NTT, inverse normalized; natural-order input/output.
 * 中文：原地二进制 NTT，逆变换自动除以长度，输入输出均为自然顺序。
 * @details Length must be a positive power of two dividing prime modulus-1. O(n log n).
 * 中文：长度须为正的 2 次幂且整除质数模数减一，O(n log n)；动态模数也支持。 */
template<class Mint> void ntt(vector<Mint>& a,bool inverse=false){
    size_t n=a.size();int p=(int)Mint::mod();
    if(!n || (n&(n-1)) || n>(size_t)(p-1) || (p-1)%n || !convolution_detail::prime32(p))
        throw invalid_argument("NTT requires prime modulus and supported power-of-two length");
    int root=convolution_detail::primitive_root(p);
    for(size_t i=1,j=0;i<n;++i){size_t bit=n>>1;while(j&bit){j^=bit;bit>>=1;}j^=bit;if(i<j)swap(a[i],a[j]);}
    for(size_t width=2;width<=n;width*=2){
        Mint step=Mint(root).pow((p-1)/width);if(inverse)step=step.inv();
        for(size_t l=0;l<n;l+=width){Mint w=1;for(size_t j=0;j<width/2;++j){
            Mint u=a[l+j],v=a[l+j+width/2]*w;a[l+j]=u+v;a[l+j+width/2]=u-v;w*=step;
        }}
    }
    if(inverse){Mint scale=Mint(n).inv();for(auto& x:a)x*=scale;}
}
namespace convolution_detail {
template<class Mint> vector<Mint> direct(vector<Mint> a,vector<Mint> b){
    if(a.empty() || b.empty())return {};
    size_t length=a.size()+b.size()-1,n=1;while(n<length)n*=2;
    a.resize(n);b.resize(n);ntt(a);ntt(b);
    for(size_t i=0;i<n;++i)a[i]*=b[i];ntt(a,true);a.resize(length);return a;
}
inline constexpr ll P1=167772161,P2=469762049,P3=1224736769;
inline i128 reconstruct(ll a,ll b,ll c){
    static const ll inv12=nt::inv_mod(P1,P2),inv123=nt::inv_mod(P1*P2%P3,P3);
    ll t=(b-a)%P2;if(t<0)t+=P2;t=(i128)t*inv12%P2;
    i128 value=a+(i128)P1*t;
    ll u=(c-(ll)(value%P3)+P3)%P3;u=(i128)u*inv123%P3;
    return value+(i128)P1*P2*u;
}
template<int P,class T> vector<StaticModInt<P>> residues(const vector<T>& a){
    vector<StaticModInt<P>> result;result.reserve(a.size());for(const auto& x:a)result.emplace_back(x);return result;
}
template<class T> auto triple(const vector<T>& a,const vector<T>& b){
    if(a.size()+b.size()-1>(1u<<24))throw length_error("CRT convolution length exceeds 2^24");
    auto x=direct(residues<P1>(a),residues<P1>(b));
    auto y=direct(residues<P2>(a),residues<P2>(b));
    auto z=direct(residues<P3>(a),residues<P3>(b));
    return tuple{std::move(x),std::move(y),std::move(z)};
}
}
/** @brief Modular convolution; supports static/dynamic modints with mod/val/pow/inv and arithmetic.
 * 中文：模卷积，支持提供 mod/val/pow/inv 及四则运算的静态/动态模整数。
 * @details Empty inputs return empty. Short side <=32 uses O(nm); otherwise NTT or three-prime CRT, O(N log N).
 * 中文：空输入返回空；短边不超过 32 时朴素 O(nm)，否则 NTT 或三模 CRT，O(N log N)。
 * Modulus must be in [1,INT_MAX]. Non-NTT moduli use CRT with output length <=2^24, including composite moduli.
 * 中文：模数须在 [1,INT_MAX]；非 NTT 模数使用 CRT，输出长度须 <=2^24，也支持合数模数。 */
template<class Mint> vector<Mint> convolution(const vector<Mint>& a,const vector<Mint>& b){
    if(a.empty() || b.empty())return {};
    ll p=Mint::mod();if(p<1 || p>numeric_limits<int>::max())throw invalid_argument("unsupported convolution modulus");
    size_t length=a.size()+b.size()-1;
    if(min(a.size(),b.size())<=32){vector<Mint> result(length);for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)result[i+j]+=a[i]*b[j];return result;}
    size_t n=1;while(n<length)n*=2;
    if((p-1)%n==0 && convolution_detail::prime32((int)p))return convolution_detail::direct(a,b);
    vector<ll> x,y;x.reserve(a.size());y.reserve(b.size());
    for(const auto& v:a)x.push_back(v.val());for(const auto& v:b)y.push_back(v.val());
    auto [c1,c2,c3]=convolution_detail::triple(x,y);vector<Mint> result(length);
    for(size_t i=0;i<length;++i)result[i]=Mint((ll)(convolution_detail::reconstruct(c1[i].val(),c2[i].val(),c3[i].val())%p));
    return result;
}
/// @brief vec/V overload, returning std::vector; no input copy. / vec/V 重载，返回 std::vector，不复制输入。
template<class Mint> vector<Mint> convolution(const vec<Mint>& a,const vec<Mint>& b){return convolution(a.as_vector(),b.as_vector());}
/** @brief Signed integer convolution using three NTT primes, O(N log N), output length <=2^24.
 * 中文：三模 NTT 有符号整数卷积，O(N log N)，输出长度 <=2^24。
 * @details Every exact output coefficient must fit ll; otherwise the caller violates the contract.
 * 中文：每个精确结果必须能放入 ll；超出此范围不保证可检测，检测到溢出时抛异常。 */
inline vector<ll> convolution_ll(const vector<ll>& a,const vector<ll>& b){
    if(a.empty() || b.empty())return {};
    auto [x,y,z]=convolution_detail::triple(a,b);vector<ll> result(x.size());
    constexpr i128 product=(i128)convolution_detail::P1*convolution_detail::P2*convolution_detail::P3;
    for(size_t i=0;i<x.size();++i){i128 value=convolution_detail::reconstruct(x[i].val(),y[i].val(),z[i].val());
        if(value>product/2)value-=product;
        if(value<numeric_limits<ll>::min() || value>numeric_limits<ll>::max())throw overflow_error("integer convolution coefficient overflow");
        result[i]=(ll)value;
    }return result;
}
}
