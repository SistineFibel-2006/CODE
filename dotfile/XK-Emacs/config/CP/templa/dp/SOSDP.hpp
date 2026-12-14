#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
namespace detail {
inline void subset_table(size_t size){if(!size || (size&(size-1)))throw invalid_argument("SOS table size must be a power of two");}
}
/** @brief Sum-over-subsets zeta transform; output[mask]=sum(input[sub], sub subset-of mask).
 * 中文：子集 zeta 变换，output[mask]=所有子集 sub 的 input[sub] 之和，含空集和自身。
 * @details Length must be 2^n; O(n*2^n) time, O(2^n) space. This is not O(3^n) partition DP.
 * 中文：长度须为 2^n，O(n*2^n) 时间/O(2^n) 空间；不同于 O(3^n) 子集划分 DP。 */
template<class T> vector<T> subset_zeta(vector<T> a){
    detail::subset_table(a.size());for(size_t bit=1;bit<a.size();bit<<=1)for(size_t mask=0;mask<a.size();++mask)if(mask&bit)a[mask]+=a[mask^bit];return a;
}
/// @brief Inverse subset zeta; requires subtraction, same complexity. / 子集 zeta 的逆变换，需要减法，复杂度相同。
template<class T> vector<T> subset_mobius(vector<T> a){
    detail::subset_table(a.size());for(size_t bit=1;bit<a.size();bit<<=1)for(size_t mask=0;mask<a.size();++mask)if(mask&bit)a[mask]-=a[mask^bit];return a;
}
/// @brief Sum-over-supersets transform, including self. / 超集 zeta 变换，包含自身，O(n*2^n)。
template<class T> vector<T> superset_zeta(vector<T> a){
    detail::subset_table(a.size());for(size_t bit=1;bit<a.size();bit<<=1)for(size_t mask=0;mask<a.size();++mask)if(!(mask&bit))a[mask]+=a[mask|bit];return a;
}
/// @brief Inverse superset zeta. / 超集 zeta 的逆变换，O(n*2^n)。
template<class T> vector<T> superset_mobius(vector<T> a){
    detail::subset_table(a.size());for(size_t bit=1;bit<a.size();bit<<=1)for(size_t mask=0;mask<a.size();++mask)if(!(mask&bit))a[mask]-=a[mask|bit];return a;
}
}
