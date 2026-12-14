#pragma once
#include "NumberTheory.hpp"

namespace xk {
namespace mod_detail {
template<int M> struct Fixed {
    static_assert(M>=1,"modulus must be positive");
    static constexpr int modulus() {return M;}
};
template<int Id> struct Runtime {
    static inline int current=998244353;
    static int modulus(){return current;}
    static void set(int m){if(m<1)throw invalid_argument("modulus must be positive");current=m;}
};
}
/** @brief Lightweight modular integer; no global aliases or factorial allocation.
 * 中文：轻量模整数，不定义全局 mint/mm，不自动分配阶乘表。
 * @details Use StaticModInt<M> or DynamicModInt<Id>; 1<=mod<=INT_MAX. Division requires coprimality.
 * 中文：使用 StaticModInt<M> 或 DynamicModInt<Id>，模数为正 int，除数必须与模数互质。 */
template<class Policy> class BasicModInt {
    uint32_t value=0;
public:
    BasicModInt()=default;
    template<class T, enable_if_t<is_integral_v<T>,int> =0>
    BasicModInt(T x) {
        if constexpr(is_signed_v<T>){i128 r=(i128)x%mod();if(r<0)r+=mod();value=(uint32_t)r;}
        else value=(uint32_t)((u128)x%mod());
    }
    static int mod(){return Policy::modulus();}
    /// @brief Sets a runtime modulus; rebuild all values/tables after changing it.
    /// 中文：设置动态模数；更改后必须重建所有数值和预处理表，仅动态类型可调用。
    static void set_mod(int m){Policy::set(m);}
    /// @brief Raw residue, requires 0<=x<mod(). / 原始余数，要求 0<=x<mod()。
    static BasicModInt raw(uint32_t x){assert(x<(uint32_t)mod());BasicModInt a;a.value=x;return a;}
    uint32_t val()const{return value;}
    BasicModInt& operator+=(BasicModInt b){uint32_t x=value+b.value;if(x>=(uint32_t)mod())x-=mod();value=x;return *this;}
    BasicModInt& operator-=(BasicModInt b){value=value>=b.value?value-b.value:value+(uint32_t)mod()-b.value;return *this;}
    BasicModInt& operator*=(BasicModInt b){value=(uint64_t)value*b.value%mod();return *this;}
    BasicModInt& operator/=(BasicModInt b){return *this*=b.inv();}
    BasicModInt operator+()const{return *this;}
    BasicModInt operator-()const{return BasicModInt{}-*this;}
    BasicModInt& operator++(){return *this+=1;}
    BasicModInt& operator--(){return *this-=1;}
    BasicModInt operator++(int){auto old=*this;++*this;return old;}
    BasicModInt operator--(int){auto old=*this;--*this;return old;}
    /// @brief Nonnegative power, O(log n). / 非负整数次幂，O(log n)。
    BasicModInt pow(ll n)const{return nt::pow_mod(value,n,mod());}
    /// @brief Extended-Euclidean inverse; throws if no inverse exists.
    /// 中文：扩展欧几里得求逆，不可逆则抛出异常；支持合数模数。
    BasicModInt inv()const{return nt::inv_mod(value,mod());}
    friend BasicModInt operator+(BasicModInt a,BasicModInt b){return a+=b;}
    friend BasicModInt operator-(BasicModInt a,BasicModInt b){return a-=b;}
    friend BasicModInt operator*(BasicModInt a,BasicModInt b){return a*=b;}
    friend BasicModInt operator/(BasicModInt a,BasicModInt b){return a/=b;}
    friend bool operator==(BasicModInt a,BasicModInt b){return a.value==b.value;}
    friend bool operator!=(BasicModInt a,BasicModInt b){return !(a==b);}
    friend ostream& operator<<(ostream& out,BasicModInt a){return out<<a.value;}
    friend istream& operator>>(istream& in,BasicModInt& a){ll x;if(in>>x)a=x;return in;}
};
/// @brief Fixed positive int modulus. / 编译期正 int 模数。
template<int M> using StaticModInt=BasicModInt<mod_detail::Fixed<M>>;
/// @brief Independent runtime modulus per Id, initially 998244353. / 每个 Id 独立动态模数，初始 998244353。
template<int Id=0> using DynamicModInt=BasicModInt<mod_detail::Runtime<Id>>;
using ModInt998244353=StaticModInt<998244353>;
using ModInt1000000007=StaticModInt<1000000007>;
}
