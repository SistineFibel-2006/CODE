#pragma once
#include "DPCommon.hpp"
#include "../graph/TopologicalSort.hpp"

namespace xk::dp {
/** @brief Number of directed paths from source to every vertex in a DAG, O(n+m).
 * 中文：DAG 中从 source 到各点的路径数，O(n+m)，source 到自身包含一条零长度路径。
 * @details Parallel edges are distinct choices. Throws on any cycle, including unreachable cycles.
 * 中文：重边分别计数；图中任何有向环（含不可达环）均抛异常，顶点从 0 开始。 */
template<class Count> vector<Count> dag_path_counts(const vector<vector<int>>& graph,int source){
    int n=graph.size();if(source<0 || source>=n)throw out_of_range("DAG source");
    for(const auto& row:graph)for(int v:row)if(v<0 || v>=n)throw out_of_range("DAG target");
    auto [order,acyclic]=xk::topological_sort(graph);if(!acyclic)throw invalid_argument("DAG DP requires acyclic graph");
    vector<Count> ways(n);ways[source]=Count(1);for(int u:order)for(int v:graph[u])ways[v]+=ways[u];return ways;
}
/** @brief DAG shortest paths, supporting negative edges, O(n+m); nullopt means unreachable.
 * 中文：支持负边权的 DAG 最短路，O(n+m)，nullopt 表示不可达，溢出抛异常。
 * @details graph[u] contains {v,cost}; rejects cycles anywhere in the graph.
 * 中文：graph[u] 存 {终点,代价}，拒绝任何有向环；按拓扑序分发转移。 */
inline vector<optional<ll>> dag_shortest_paths(const vector<vector<pair<int,ll>>>& graph,int source){
    int n=graph.size();if(source<0 || source>=n)throw out_of_range("DAG source");vector<vector<int>> adjacency(n);
    for(int u=0;u<n;++u)for(auto [v,w]:graph[u]){if(v<0 || v>=n)throw out_of_range("DAG target");adjacency[u].push_back(v);}
    auto [order,acyclic]=xk::topological_sort(adjacency);if(!acyclic)throw invalid_argument("DAG DP requires acyclic graph");
    vector<optional<ll>> distance(n);distance[source]=0;
    for(int u:order)if(distance[u])for(auto [v,w]:graph[u])detail::minimize(distance[v],detail::checked_add(*distance[u],w));return distance;
}
}
