#pragma once
#include "../base.hpp"

/**
 * @brief Compressed sparse row representation for a static undirected graph.
 * 中文：静态无向图的压缩稀疏行（CSR）表示。
 * @details Construct once from n and an edge list; iteration over each vertex is cache-friendly.
 * 中文：用 n 和边列表构造一次；按顶点遍历邻接点时具有良好的缓存局部性。
 */
// compressed sparse row format
// 中文：压缩稀疏行（CSR）存储格式。

class fast_graph{
    using I = vector<int>::iterator;
    struct edges{
        I l, r;
        bool empty() const { return l == r; }
        size_t size() const { return r - l; }
        auto begin() const { return l; }
        auto end() const { return r; }
        int operator[](size_t i) const { return l[i]; }
    };
    
    vector<int> mem,offset;
    vector<edges> g;
    void bind_views(){
        g.resize(offset.empty()?0:offset.size()-1);
        for(size_t i=0;i<g.size();++i)g[i]={mem.begin()+offset[i],mem.begin()+offset[i+1]};
    }
public:
    fast_graph() = default;
    fast_graph(int n, vector<pair<int,int>> edge):mem(edge.size()*2),offset(n+1){
        for(auto [a,b]:edge){assert(a>=0 && a<n && b>=0 && b<n);++offset[a+1];++offset[b+1];}
        for(int i=0;i<n;++i)offset[i+1]+=offset[i];
        auto cursor=offset;
        for(auto [a,b]:edge){mem[cursor[a]++]=b;mem[cursor[b]++]=a;}
        bind_views();
    }
    fast_graph(const fast_graph& other):mem(other.mem),offset(other.offset){bind_views();}
    fast_graph& operator=(const fast_graph& other){if(this!=&other){mem=other.mem;offset=other.offset;bind_views();}return *this;}
    fast_graph(fast_graph&& other) noexcept:mem(std::move(other.mem)),offset(std::move(other.offset)),g(std::move(other.g)){}
    fast_graph& operator=(fast_graph&& other) noexcept{mem=std::move(other.mem);offset=std::move(other.offset);g=std::move(other.g);return *this;}
    bool empty() const { return g.empty(); }
    size_t size() const { return g.size(); }
    auto begin() const { return g.begin(); }
    auto end() const { return g.end(); }
    const auto& operator[](size_t i) const { return g[i]; }
};
