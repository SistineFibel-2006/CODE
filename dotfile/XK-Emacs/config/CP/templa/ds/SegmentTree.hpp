#pragma once
#include "../base.hpp"

/**
 * @brief Segment trees for customizable range aggregation and common min/max/sum queries.
 * 中文：支持自定义区间聚合以及常见区间最小值、最大值、求和查询的线段树。
 * @details The generic SegmentTree is an abstract base; RmQ, RMQ, and RSQ provide common operations.
 * 中文：通用 SegmentTree 是抽象基类；RmQ、RMQ 和 RSQ 提供常见操作。
 */
/** @brief Abstract base for a customizable range-aggregation segment tree.
 * 中文：可自定义区间聚合线段树的抽象基类。 */
template<class T>
struct SegmentTree{
    virtual T f(const T&, const T&) const = 0;
    const T def_value;
    ll size = 1, rank = 0, expected_size;
    vector<T> data;
    /// @brief Creates a tree with n elements initialized to def_value.
    /// 中文：创建含 n 个元素、初值为 def_value 的线段树。
    SegmentTree(ll n, const T& def_value): def_value(def_value), expected_size(n){
        while(size < expected_size){
            size *= 2;
            rank++;
        }
        data.assign(size * 2, def_value);
    }
    SegmentTree(const vector<T>& v, const T& def_value): def_value(def_value), expected_size(v.size()){
        while(size < expected_size){
            size *= 2;
            rank++;
        }
        data.assign(size * 2, def_value);
        for(ll i = 0; i < v.size(); i++) data[size + i] = v[i];
        // for(ll i = Base::size; --i;) Base::data[i] = f(Base::data[i * 2], Base::data[i * 2 + 1]);
    }
    T operator[](ll at) const {
        return data[size + at];
    }
    void update(ll at){
        while(at /= 2) data[at] = f(data[at * 2], data[at * 2 + 1]);
    }
    /// @brief Replaces element at with val.
    /// 中文：将位置 at 的元素设为 val。
    void set(ll at, const T& val){
        at += size;
        data[at] = val;
        update(at);
    }
    void add(ll at, const T& val){
        at += size;
        data[at] += val;
        update(at);
    }
    /// @brief Returns the aggregate on the half-open interval [l,r).
    /// 中文：返回半开区间 [l,r) 的聚合值。
    T get(ll l, ll r) const {
        T L = def_value, R = def_value;
        l += size; r += size;
        for(; l < r; l /= 2, r /= 2){
            if(l & 1) L = f(L, data[l++]);
            if(r & 1) R = f(data[--r], R);
        }
        return f(L, R);
    }
    /// @brief Finds the largest x with check(get(l,x)) true; check must be monotone.
    /// 中文：查找满足 check(get(l,x)) 为真的最大 x；check 必须单调。
    template<class F> ll find_last(const F& check, ll l = 0) const {
        if(l == expected_size) return expected_size;
        ll height = 0, at = l + size;
        T val = def_value;
        for(; height <= rank; height++) if(at >> height & 1){
            T val2 = f(val, data[at >> height]);
            if(check(val2)){
                at += 1 << height;
                if(at == size * 2) return expected_size;
                val = val2;
            }
            else break;
        }
        for(; height--; ){
            T val2 = f(val, data[at >> height]);
            if(check(val2)){
                at += 1 << height;
                if(at == size * 2) return expected_size;
                val = val2;
            }
        }
        return min(at - size, expected_size);
    }
    /// @brief Finds the smallest x with check(get(x,r)) true; check must be monotone.
    /// 中文：查找满足 check(get(x,r)) 为真的最小 x；check 必须单调。
    template<class F> ll find_first(const F& check, ll r) const {
        if(!r) return 0;
        ll height = 0, at = r + size;
        T val = def_value;
        for(; height <= rank; height++) if(at >> height & 1){
            T val2 = f(val, data[at >> height ^ 1]);
            if(check(val2)){
                at -= 1 << height;
                if(at == size) return 0;
                val = val2;
            }
            else break;
        }
        for(; height--; ){
            T val2 = f(val, data[(at >> height) - 1]);
            if(check(val2)){
                at -= 1 << height;
                if(at == size) return 0;
                val = val2;
            }
        }
        return at - size;
    }
    void clear(){
        for(auto& i : data) i = def_value;
    }
};
template<class T>
struct RmQ : SegmentTree<T>{
    using Base = SegmentTree<T>;
    T f(const T& a, const T& b) const {return min(a, b);}
    RmQ(ll n, const T& def_value) : Base(n, def_value){}
    RmQ(const vector<T>& v, const T& def_value) : Base(v, def_value){
        for(ll i = Base::size; --i;) Base::data[i] = f(Base::data[i * 2], Base::data[i * 2 + 1]);
    }
};
template<class T>
struct RMQ : SegmentTree<T>{
    using Base = SegmentTree<T>;
    T f(const T& a, const T& b) const {return max(a, b);}
    RMQ(ll n, const T& def_value) : Base(n, def_value){}
    RMQ(const vector<T>& v, const T& def_value) : Base(v, def_value){
        for(ll i = Base::size; --i;) Base::data[i] = f(Base::data[i * 2], Base::data[i * 2 + 1]);
    }
};
template<class T>
struct RSQ : SegmentTree<T>{
    using Base = SegmentTree<T>;
    T f(const T& a, const T& b) const {return a + b;}
    RSQ(ll n, const T& def_value = T()) : Base(n, def_value){}
    RSQ(const vector<T>& v, const T& def_value = T()) : Base(v, def_value){
        for(ll i = Base::size; --i;) Base::data[i] = f(Base::data[i * 2], Base::data[i * 2 + 1]);
    }
};


// Simple max-only alternative for integer values.
// 中文：仅支持整数区间最大值的简易替代实现。
/** @brief Simple range-maximum segment tree with point assignment.
 * 中文：支持单点赋值和区间最大值查询的简易线段树。 */
struct MaxSegmentTree{
    ll size = 1;
    vector<ll> data;
    MaxSegmentTree(ll n){
        while(size < n) size *= 2;
        data.assign(size * 2, -LINF);
    }
    void update(ll at){
        while(at /= 2) data[at] = max(data[at * 2], data[at * 2 + 1]);
    }
    void set(ll at, ll val){
        at += size;
        data[at] = val;
        update(at);
    }
    ll get(ll l, ll r){
        ll ans = -LINF;
        l += size; r += size;
        for(; l < r; l /= 2, r /= 2){
            if(l & 1) chmax(ans, data[l++]);
            if(r & 1) chmax(ans, data[--r]);
        }
        return ans;
    }
};


template <class S, S op(S, S)>
struct Segtree {
  int n, s;
  S e;
  V<S> d;
  Segtree() = default;
  Segtree(unsigned n, S e) : n(n), s(bit_ceil(n)), e(e) {
    d.assign(2 * s, e);
  }
  Segtree(const vector<S>& v, S e) : Segtree(v.size(), e) {
    ranges::copy(v, d.begin() + s);
    for (int i = s - 1; i >= 1; i--)
      d[i] = op(d[2 * i], d[2 * i + 1]);
  }
  void set(int p, S x) {
    d[p += s] = x;
    while ((p >>= 1) >= 1)
      d[p] = op(d[2 * p], d[2 * p + 1]);
  }
  S get(int p) {
    return d[p + s];
  }
  S prod(int l, int r) {
    S sml = e, smr = e;
    l += s, r += s;
    while (l < r) {
      if (l & 1) sml = op(sml, d[l++]);
      if (r & 1) smr = op(d[--r], smr);
      l >>= 1, r >>= 1;
    }
    return op(sml, smr);
  }
  template <class G>
  int max_right(int l, G f) {
    if (l == n) return n;
    l += s;
    S sm = e;
    while (1) {
      while (l % 2 == 0) l >>= 1;
      S t = op(sm, d[l]);
      if (!f(t)) break;
      sm = t;
      if (l++, (l & -l) == l) return n;
    }
    while (l < s) {
      l = 2 * l;
      if (S t = op(sm, d[l]); f(t)) sm = t, l++;
    }
    return l - s;
  }
  template <class F>
  int min_left(int r, F f) {
    if (r == 0) return 0;
    r += s;
    S sm = e;
    while (1) {
      r--;
      while (r > 1 && (r % 2)) r >>= 1;
      S t = op(d[r], sm);
      if (!f(t)) break;
      sm = t;
      if ((r & -r) == r) return 0;
    }
    while (r < s) {
      r = 2 * r + 1;
      if (S t = op(d[r], sm); f(t)) sm = t, r--;
    }
    return r + 1 - s;
  }
};
