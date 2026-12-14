#pragma once
#include "../base.hpp"
namespace xk {
/** @brief An undirected weighted edge; id is the caller's original edge ID.
 * 中文：无向带权边，id 为调用者指定的原始边编号。 */
template<class Weight=ll> struct MSTEdge {int u,v; Weight weight; int id=-1;};
/** @brief Minimum spanning forest result: total weight, chosen edge IDs and component count.
 * 中文：最小生成森林结果，包含总权值、所选边编号和连通分量数。 */
template<class Weight> struct MSTResult {Weight weight{}; vector<int> edge_ids; int components;};
/** @brief Kruskal minimum spanning forest, O(m log m); negative weights and parallel edges are supported.
 * 中文：Kruskal 最小生成森林，复杂度 O(m log m)，支持负权和重边。
 * @details Missing edge IDs are replaced by input positions; components==1 means a spanning tree when n>0.
 * 中文：未指定的边编号使用输入位置；n>0 时 components==1 表示得到生成树。 */
template<class Weight>
MSTResult<Weight> kruskal(int n, vector<MSTEdge<Weight>> edges) {
    for(int i=0;i<(int)edges.size();++i) if(edges[i].id<0) edges[i].id=i;
    sort(edges.begin(),edges.end(),[](const auto& a,const auto& b){return a.weight<b.weight;});
    vector<int> parent(n,-1);
    auto root=[&](int u) {int r=u;while(parent[r]>=0) r=parent[r];while(u!=r){int v=parent[u];parent[u]=r;u=v;}return r;};
    MSTResult<Weight> result{Weight{}, {}, n};
    for(const auto& e:edges) {
        int u=root(e.u),v=root(e.v); if(u==v) continue;
        if(parent[u]>parent[v]) swap(u,v);
        parent[u]+=parent[v]; parent[v]=u;
        result.weight+=e.weight;result.edge_ids.push_back(e.id);--result.components;
    }
    return result;
}
} // namespace xk
