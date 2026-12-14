#pragma once
#include "Convolution.hpp"

namespace xk {
/** @brief Formal power series with project-owned convolution and Newton iteration.
 * 中文：使用项目内卷积及牛顿迭代的形式幂级数，系数按 x^0,x^1,... 存储。
 * @details inv/log/exp/pow use O(N log N) arithmetic with NTT convolution. Division is series division;
 * div/divmod implement polynomial division. Modulus must stay unchanged during the object's lifetime.
 * 中文：NTT 下 inv/log/exp/pow 为 O(N log N)；/ 是形式级数除法，div/divmod 是多项式除法。
 * Dynamic modints are supported. Integral/log/exp require 1..degree invertible (prime modulus > degree suffices).
 * 中文：支持动态模整数，使用期间不可改变模数；积分/log/exp 要求所需整数可逆（质数模数大于次数即可）。 */
template<class Mint> struct FormalPowerSeries {
    using Self=FormalPowerSeries;
    vector<Mint> a;
    FormalPowerSeries()=default;
    explicit FormalPowerSeries(ll n):a(checked_size(n)){}
    FormalPowerSeries(const vector<Mint>& values):a(values){}
    FormalPowerSeries(vector<Mint>&& values):a(std::move(values)){}
    FormalPowerSeries(initializer_list<Mint> values):a(values){}
    static size_t checked_size(ll n){if(n<0)throw invalid_argument("negative FPS size");return (size_t)n;}
    ll size()const{return (ll)a.size();}
    Mint& operator[](ll i){return a[i];}
    Mint operator[](ll i)const{return a[i];}
    auto begin(){return a.begin();} auto end(){return a.end();}
    auto begin()const{return a.begin();} auto end()const{return a.end();}
    Self& resize(ll n){a.resize(checked_size(n));return *this;}
    Self& resize(const Self& other){if(size()<other.size())resize(other.size());return *this;}
    /// @brief First n coefficients, padded with zeros. / 取前 n 项，不足补零。
    Self prefix(ll n)const{Self result(n);copy_n(a.begin(),min(size(),n),result.a.begin());return result;}
    Self& operator+=(const Self& b){resize(b);for(ll i=0;i<b.size();++i)a[i]+=b[i];return *this;}
    Self& operator-=(const Self& b){resize(b);for(ll i=0;i<b.size();++i)a[i]-=b[i];return *this;}
    Self operator+(const Self& b)const{Self r=*this;return r+=b;}
    Self operator-(const Self& b)const{Self r=*this;return r-=b;}
    Self operator-()const{Self r=*this;for(auto& x:r.a)x=-x;return r;}
    Self operator*(const Self& b)const{return convolution(a,b.a);}
    Self& operator*=(const Self& b){a=convolution(a,b.a);return *this;}
    /// @brief Multiplicative inverse modulo x^n; constant coefficient must be invertible.
    /// 中文：求模 x^n 的乘法逆元；常数项须可逆，n=-1 使用原长度。
    Self inv(ll n=-1)const{
        if(n==-1)n=size();checked_size(n);if(!n)return {};
        if(a.empty())throw domain_error("inverse of empty FPS");
        Self result{a[0].inv()};
        while(result.size()<n){ll k=min(n,result.size()*2);Self error=(prefix(k)*result).prefix(k);
            for(auto& x:error.a)x=-x;error[0]+=Mint(2);result=(result*error).prefix(k);}
        return result;
    }
    /// @brief Series division truncated to the dividend length. / 形式级数除法，截断到被除式长度。
    Self& operator/=(const Self& b){ll n=size();*this=(*this*b.inv(n)).prefix(n);return *this;}
    Self operator/(const Self& b)const{Self r=*this;return r/=b;}
    /// @brief Polynomial quotient; divisor must be nonempty with nonzero invertible leading coefficient.
    /// 中文：多项式商；除式非空、最高项非零且可逆，返回规范化商。
    Self div(const Self& b)const{
        if(b.a.empty() || b.a.back()==Mint(0))throw domain_error("zero leading divisor coefficient");
        Self x=*this;while(!x.a.empty() && x.a.back()==Mint(0))x.a.pop_back();
        if(x.size()<b.size())return {};
        ll n=x.size()-b.size()+1;Self y=b;
        reverse(x.begin(),x.end());reverse(y.begin(),y.end());
        Self result=(x.prefix(n)*y.inv(n)).prefix(n);reverse(result.begin(),result.end());return result;
    }
    pair<Self,Self> divmod(const Self& b)const{Self q=div(b);return {q,(*this-b*q).prefix(b.size()-1)};}
    Self operator%(const Self& b)const{return divmod(b).second;}
    /// @brief Derivative, optionally truncated to at most n coefficients (no padding).
    /// 中文：形式导数；n>=0 时最多保留 n 项，不补零。
    Self D(ll n=-1)const{
        if(n<-1)throw invalid_argument("invalid derivative size");
        ll length=max(0LL,size()-1);if(n>=0)length=min(length,n);Self result(length);
        for(ll i=0;i<length;++i)result[i]=a[i+1]*Mint(i+1);return result;
    }
    /// @brief Integral with zero constant, using one modular inverse and prefix products, O(n).
    /// 中文：常数为零的积分，通过前缀积和一次求逆实现 O(n)，要求 1..size() 可逆。
    Self integral()const{
        ll n=size();Self result(n+1);vector<Mint> factorial(n+1,Mint(1));
        for(ll i=1;i<=n;++i)factorial[i]=factorial[i-1]*Mint(i);
        Mint inverse=factorial[n].inv();
        for(ll i=n;i>0;--i){result[i]=a[i-1]*factorial[i-1]*inverse;inverse*=Mint(i);}
        return result;
    }
    /// @brief log modulo x^n; requires constant term 1 and invertible integration denominators.
    /// 中文：求模 x^n 的 log，要求常数项为 1 且积分分母可逆。
    Self log(ll n=-1)const{
        if(n==-1)n=size();checked_size(n);if(!n)return {};
        if(a.empty() || a[0]!=Mint(1))throw domain_error("FPS log requires constant 1");
        return (D(n-1)*inv(n)).prefix(n-1).integral();
    }
    /// @brief exp modulo x^n; requires constant term 0 (empty means zero).
    /// 中文：求模 x^n 的 exp，要求常数项为 0，空输入视为零。
    Self exp(ll n=-1)const{
        if(n==-1)n=size();checked_size(n);if(!n)return {};
        if(!a.empty() && a[0]!=Mint(0))throw domain_error("FPS exp requires constant 0");
        Self result{Mint(1)};
        while(result.size()<n){ll k=min(n,result.size()*2);Self correction=prefix(k)-result.log(k);correction[0]+=Mint(1);result=(result*correction).prefix(k);}
        return result;
    }
    /// @brief Nonnegative integer power modulo x^n; normalized leading coefficient and denominators must be invertible.
    /// 中文：非负整数次幂模 x^n，去除前导零后的首项及 log/exp 分母须可逆；k=0 返回单位级数。
    Self pow(ll k,ll n=-1)const{
        if(n==-1)n=size();checked_size(n);if(k<0)throw invalid_argument("negative FPS exponent");
        if(!n)return {};if(!k){Self result(n);result[0]=1;return result;}
        ll first=0;while(first<size() && a[first]==Mint(0))++first;
        if(first==size() || (first>0 && k>(n-1)/first))return Self(n);
        ll shift=first*k,length=n-shift;Mint leading=a[first],inverse=leading.inv();
        Self unit(length);for(ll i=0;i<length && first+i<size();++i)unit[i]=a[first+i]*inverse;
        Self exponent=unit.log(length);for(auto& x:exponent.a)x*=Mint(k);
        Self result=exponent.exp(length);Mint scale=leading.pow(k);for(auto& x:result.a)x*=scale;
        result.a.insert(result.a.begin(),shift,Mint(0));return result;
    }
};
}
/// @brief Legacy default FPS type, modulus 998244353. / 兼容旧接口的默认 FPS，模数 998244353。
using Modint=xk::ModInt998244353;
using Poly=xk::FormalPowerSeries<Modint>;
