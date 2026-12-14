#pragma once
#include "../base.hpp"

/**
 * @brief Heavy-light decomposition for LCA, paths, and subtrees.
 * 中文：用于 LCA、路径和子树操作的重轻链分解。
 * @details Callbacks receive half-open ranges in decomposition order.
 * 中文：回调接收重轻链顺序中的半开区间。
 */
/**
 * @brief Heavy-light decomposition for a tree.
 * 中文：对树进行重轻链分解。
 * @tparam Graph adjacency-list type with size() and range iteration on g[u].
 * 中文：图的邻接表类型，需提供 size() 和对 g[u] 的范围遍历。
 * @details Vertex paths and subtrees are reported as half-open ranges in the
 * 中文：顶点路径和子树以半开区间表示，区间基于
 * decomposition order. Edge paths exclude the LCA position.
 * 中文：分解顺序。边路径不包含 LCA 所在位置。
 */
template<class Graph> struct HLDecomposition{
    ll n;
    const Graph& g;
    vector<ll> index, invex, light_root, heavy_root, siz;
    HLDecomposition(const Graph& g, ll root = 0): n(g.size()), g(g), index(n), invex(n), light_root(n), heavy_root(n), siz(n, 1){
        dfs(-1, root);
        n = 0;
        dfs2(-1, root, -1, 0);
        vector<ll> siz2(n);
        for(ll i = 0; i < n; i++) siz2[index[i]] = siz[i];
        swap(siz, siz2);
    }
    void dfs(ll from, ll at){
        for(auto& i : g[at]) if(i != from){
            dfs(at, i);
            siz[at] += siz[i];
        }
    }
    void dfs2(ll from, ll at, ll light, ll heavy){
        invex[n] = at;
        light_root[n] = light;
        heavy_root[n] = heavy;
        index[at] = n++;
        ll max = -1, maxdex = -1;
        for(auto& i : g[at]) if(i != from && chmax(max, siz[i])) maxdex = i;
        if(maxdex == -1) return;
        dfs2(at, maxdex, light, heavy);
        for(auto& i : g[at]) if(i != from && i != maxdex) dfs2(at, i, index[at], n);
    }
    /// @brief Returns the lowest common ancestor of vertices a and b.
    /// 中文：返回顶点 a 和 b 的最近公共祖先。
    ll lca(ll a, ll b){
        a = index[a]; b = index[b];
        while(true){
            if(a > b) swap(a, b);
            if(heavy_root[a] == heavy_root[b]) return invex[a];
            b = light_root[b];
        }
    }
    /// @brief Calls f(l,r) for each half-open decomposition range on vertex path a..b.
    /// 中文：对顶点路径 a..b 对应的每个半开分解区间调用 f(l,r)。
    template<class T> void path_node(ll a, ll b, const T& f){
        a = index[a]; b = index[b];
        while(true){
            if(a > b) swap(a, b);
            if(heavy_root[a] == heavy_root[b]){
                f(a, b + 1);
                return;
            }
            f(heavy_root[b], b + 1);
            b = light_root[b];
        }
    }
    /// @brief Calls f(l,r) for each half-open range representing edges on path a..b.
    /// 中文：对路径 a..b 上表示边的每个半开区间调用 f(l,r)。
    template<class T> void path_edge(ll a, ll b, const T& f){
        a = index[a]; b = index[b];
        while(true){
            if(a > b) swap(a, b);
            if(a == b) return;
            if(heavy_root[a] == heavy_root[b]){
                f(a, b);
                return;
            }
            f(heavy_root[b] - 1, b);
            b = light_root[b];
        }
    }
    /// @brief Calls f(l,r) for the half-open range of vertices in a's subtree.
    /// 中文：对 a 子树对应的顶点半开区间调用 f(l,r)。
    template<class T> void subtree_node(ll a, const T& f){
        a = index[a];
        f(a, a + siz[a]);
    }
    /// @brief Calls f(l,r) for the half-open range of edges inside a's subtree.
    /// 中文：对 a 子树内部边对应的半开区间调用 f(l,r)。
    template<class T> void subtree_edge(ll a, const T& f){
        a = index[a];
        f(a, a + siz[a] - 1);
    }
};



