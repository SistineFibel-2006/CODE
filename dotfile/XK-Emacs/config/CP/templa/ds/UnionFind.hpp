#pragma once
#include "../base.hpp"

/**
 * @brief Disjoint-set union with component sizes and optional potential differences.
 * 中文：并查集，支持连通块大小及可选的势能差维护。
 * @details Use unite(a,b), root(a), and find(a,b).
 * 中文：使用 unite(a,b)、root(a) 和 find(a,b) 操作。
 */
struct UnionFind{
    vector<ll> data;
    UnionFind(ll n): data(n, -1){}
    /// @brief Merges the components of a and b; returns true if they were separate.
    /// 中文：合并 a 和 b 所属连通块；若原本不连通则返回 true。
    bool unite(ll a, ll b){
        a = root(a); b = root(b);
        if(a == b) return 0;
        if(data[a] > data[b]) swap(a, b);
        data[a] += data[b];
        data[b] = a;
        return 1;
    }
    /// @brief Returns whether a and b currently share a component.
    /// 中文：判断 a 和 b 当前是否属于同一连通块。
    bool find(ll a, ll b){ return root(a) == root(b); }
    /// @brief Returns the representative of a's component, with path compression.
    /// 中文：返回 a 所属连通块的代表元，并执行路径压缩。
    ll root(ll a){ return data[a] < 0 ? a : data[a] = root(data[a]); }
    /// @brief Returns the number of vertices in a's component.
    /// 中文：返回 a 所属连通块的顶点数。
    ll size(ll a){ return -data[root(a)]; }
    ll operator[](ll a){ return root(a); }
};


struct PartiallyPersistentUnionFind{
    vector<ll> data, last;
    vector<vector<pll>> hst;
    PartiallyPersistentUnionFind(){}
    PartiallyPersistentUnionFind(ll sz): data(sz, -1), last(sz, LINF), hst(sz){
        for(auto &i : hst) i.emplace_back(-1, -1);
    }
    bool unite(ll t, ll x, ll y){
        x = root(t, x);
        y = root(t, y);
        if(x == y)return 1;
        if(data[x] > data[y]) swap(x, y);
        data[x] += data[y];
        hst[x].emplace_back(t, data[x]);
        data[y] = x;
        last[y] = t;
        return 0;
    }
    ll root(ll t, ll x) const {
        if(t < last[x]) return x;
        return root(t, data[x]);
    }
    ll size(ll t, ll x) const {
        x = root(t, x);
        return -(--lower_bound(hst[x].begin(), hst[x].end(), pll{t, 0}))->second;
    }
    bool find(ll t, ll x, ll y) const {
        return root(t, x) == root(t, y);
    }
    ll operator()(ll t, ll x) const {
        return -(--lower_bound(hst[x].begin(), hst[x].end(), pll{t, 0}))->second;
    }
};



/** @brief DSU storing additive differences between vertices and their roots.
 * 中文：维护顶点与其根节点之间加法势能差的并查集。 */
template<class T>
struct UnionFindWithPotential{
    vector<ll> data;
    vector<T> diff;
    UnionFindWithPotential(ll n): data(n, -1), diff(n){}
    ll root(ll x){
        if (data[x] < 0) return x;
        ll r = root(data[x]);
        diff[x] = diff[x] + diff[data[x]];
        return data[x] = r;
    }
    T dist(ll x){
        root(x);
        return diff[x];
    }
    /// @brief Returns potential(y)-potential(x); requires x and y connected.
    /// 中文：返回 potential(y)-potential(x)；要求 x 和 y 连通。
    T dist(ll x, ll y){
        return dist(y) - dist(x);
    }
    /// @brief Adds constraint potential(y)-potential(x)=w; returns 1, 0, or -1.
    /// 中文：添加约束 potential(y)-potential(x)=w；成功合并返回 1，约束一致但已连通返回 0，冲突返回 -1。
    ll unite(ll x, ll y, T w){
        w = w + dist(x) - dist(y);
        ll rx = root(x), ry = root(y);
        if(rx == ry) return w == 0 ? 0 : -1;
        if(data[rx] > data[ry]){
            swap(rx, ry);
            w = -w;
        }
        data[rx] += data[ry];
        data[ry] = rx;
        diff[ry] = w;
        return 1;
    }
    bool find(ll x, ll y){
        return root(x) == root(y);
    }
};
