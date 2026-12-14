#pragma once
#include "../base.hpp"
namespace xk {
/** @brief Kahn topological sort. Returns {order, is_dag}; adjacency entries must be vertex IDs.
 * 中文：Kahn 拓扑排序，返回 {拓扑序, 是否为 DAG}；邻接表元素应为顶点编号。
 * @details For a cyclic graph, order is only the processed prefix. O(n+m).
 * 中文：存在环时 order 仅包含已处理的部分顶点。复杂度 O(n+m)。 */
template<class Graph>
pair<vector<int>,bool> topological_sort(const Graph& g) {
    int n=(int)g.size(); vector<int> degree(n), order; queue<int> q;
    for(int u=0;u<n;++u) for(int v:g[u]) ++degree[v];
    for(int u=0;u<n;++u) if(!degree[u]) q.push(u);
    while(!q.empty()) {int u=q.front();q.pop();order.push_back(u);for(int v:g[u]) if(--degree[v]==0) q.push(v);}
    bool dag=(int)order.size()==n; return {std::move(order),dag};
}
} // namespace xk
