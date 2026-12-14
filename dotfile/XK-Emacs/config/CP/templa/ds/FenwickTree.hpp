#pragma once
#include "../base.hpp"

namespace xk {
/** @brief Generic Fenwick tree for additive values (including modints); zero-based, [l,r).
 * 中文：通用加法树状数组，支持模整数；下标从 0 开始，区间 [l,r)。
 * @details T{} is zero; requires += and subtraction. O(n) build, O(log n) update/query.
 * 中文：T{} 须为零元，支持 += 和减法；O(n) 构建，O(log n) 单点加及区间和。 */
template<class T> class FenwickTree {
    vector<T> tree;
public:
    explicit FenwickTree(int n=0):tree(n){}
    explicit FenwickTree(const vector<T>& a):tree(a){for(int i=0;i<(int)tree.size();++i){int p=i|(i+1);if(p<(int)tree.size())tree[p]+=tree[i];}}
    /// @brief Adds delta at p. / 在位置 p 加上 delta。
    void add(int p,const T& delta){assert(p>=0 && p<size());for(;p<size();p|=p+1)tree[p]+=delta;}
    /// @brief Sum of [0,r), including the empty prefix. / 查询 [0,r) 的和，允许空前缀。
    T prefix_sum(int r)const{assert(r>=0 && r<=size());T result{};for(;r>0;r&=r-1)result+=tree[r-1];return result;}
    /// @brief Sum of [l,r). / 查询 [l,r) 的和。
    T sum(int l,int r)const{assert(l>=0 && l<=r && r<=size());return prefix_sum(r)-prefix_sum(l);}
    int size()const{return (int)tree.size();}
};
}
