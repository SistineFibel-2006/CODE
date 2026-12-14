#pragma once
#include "LowLink.hpp"

namespace xk {
/** @brief Vertex-biconnected blocks and a block-cut forest for an undirected multigraph.
 * 中文：无向多重图的点双连通分量与圆方森林。
 * @details Original vertices are [0,n); block nodes are [n,n+blocks.size()). Isolated vertices form singleton blocks.
 * 中文：原顶点编号为 [0,n)，分量节点编号为 [n,n+blocks.size())；孤立点独立成块。
 * Self-loops form separate singleton blocks; parallel edges are supported. Iterative O(n+m).
 * 中文：自环单独形成单顶点块；支持重边，采用迭代算法，复杂度 O(n+m)。 */
struct BiconnectedComponents : LowLink {
    vector<vector<int>> blocks, block_edges, block_cut_forest;
    explicit BiconnectedComponents(int n) : LowLink(n) {}
    /// @brief Builds blocks, their edge IDs, articulation flags and the block-cut forest.
    /// 中文：计算点双顶点集、各块的边编号、割点标记及圆方森林。
    void build() {
        LowLink::build(); blocks.clear(); block_edges.clear();
        vector<int> next(n), stack_edges, seen(n,-1); vector<bool> visited(n), loop_seen(edges.size());
        auto emit = [&](vector<int> ids, int singleton=-1) {
            int index=(int)blocks.size(); vector<int> vertices;
            if(singleton!=-1) vertices.push_back(singleton);
            for(int id:ids) for(int v:{edges[id].first,edges[id].second})
                if(seen[v]!=index) {seen[v]=index; vertices.push_back(v);}
            blocks.push_back(std::move(vertices)); block_edges.push_back(std::move(ids));
        };
        for(int root=0;root<n;++root) if(!visited[root]) {
            vector<int> st{root}; visited[root]=true;
            if(g[root].empty()) emit({},root);
            while(!st.empty()) {
                int u=st.back();
                if(next[u]<(int)g[u].size()) {
                    auto [v,id]=g[u][next[u]++];
                    if(u==v) {if(!loop_seen[id]) {loop_seen[id]=true; emit({id});} continue;}
                    if(id==parent_edge[u]) continue;
                    if(!visited[v]) {visited[v]=true; stack_edges.push_back(id); st.push_back(v);}
                    else if(order[v]<order[u]) stack_edges.push_back(id);
                } else {
                    st.pop_back(); int p=parent[u];
                    if(p!=-1 && low[u]>=order[p]) {
                        vector<int> ids;
                        while(true) {int id=stack_edges.back(); stack_edges.pop_back(); ids.push_back(id); if(id==parent_edge[u]) break;}
                        emit(std::move(ids));
                    }
                }
            }
        }
        block_cut_forest.assign(n+blocks.size(),{});
        for(int i=0;i<(int)blocks.size();++i) for(int v:blocks[i]) {
            block_cut_forest[v].push_back(n+i); block_cut_forest[n+i].push_back(v);
        }
    }
};
} // namespace xk
