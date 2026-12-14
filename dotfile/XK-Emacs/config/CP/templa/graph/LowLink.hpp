#pragma once
#include "../base.hpp"

namespace xk {
/** @brief Undirected multigraph with edge IDs, bridges, articulation points and bridge components.
 * 中文：带边编号的无向多重图，支持桥、割点、边双连通分量和桥森林。
 * @details Add edges, then call build(); supports disconnected graphs, parallel edges and self-loops. O(n+m).
 * 中文：添加边后调用 build()；支持非连通图、重边和自环，复杂度 O(n+m)。 */
struct LowLink {
    int n;
    vector<pair<int,int>> edges;
    vector<vector<pair<int,int>>> g;
    vector<int> order, low, parent, parent_edge, component;
    vector<bool> articulation, bridge;
    vector<vector<int>> bridge_forest;
    explicit LowLink(int n) : n(n), g(n) {}
    /// @brief Adds an undirected edge and returns its zero-based ID.
    /// 中文：添加无向边并返回从 0 开始的边编号。
    int add_edge(int u, int v) {
        int id = (int)edges.size(); edges.emplace_back(u,v);
        g[u].emplace_back(v,id); g[v].emplace_back(u,id); return id;
    }
    /// @brief Rebuilds all results; bridge[id], articulation[v], component[v] expose the answers.
    /// 中文：重新计算所有结果；bridge[id]、articulation[v]、component[v] 分别给出桥、割点和边双分量编号。
    void build() {
        order.assign(n,-1); low.resize(n); parent.assign(n,-1); parent_edge.assign(n,-1);
        articulation.assign(n,false); bridge.assign(edges.size(),false);
        vector<int> next(n), children(n); int timer=0;
        for(int root=0; root<n; ++root) if(order[root]==-1) {
            vector<int> st{root}; order[root]=low[root]=timer++;
            while(!st.empty()) {
                int u=st.back();
                if(next[u]<(int)g[u].size()) {
                    auto [v,id]=g[u][next[u]++];
                    if(id==parent_edge[u]) continue;
                    if(order[v]==-1) {
                        parent[v]=u; parent_edge[v]=id; ++children[u];
                        order[v]=low[v]=timer++; st.push_back(v);
                    } else low[u]=min(low[u],order[v]);
                } else {
                    st.pop_back(); int p=parent[u];
                    if(p==-1) articulation[u]=children[u]>1;
                    else {
                        low[p]=min(low[p],low[u]);
                        bridge[parent_edge[u]]=low[u]>order[p];
                        if(parent[p]!=-1 && low[u]>=order[p]) articulation[p]=true;
                    }
                }
            }
        }
        component.assign(n,-1); int count=0;
        for(int s=0;s<n;++s) if(component[s]==-1) {
            vector<int> st{s}; component[s]=count;
            while(!st.empty()) {
                int u=st.back(); st.pop_back();
                for(auto [v,id]:g[u]) if(!bridge[id] && component[v]==-1) {
                    component[v]=count; st.push_back(v);
                }
            }
            ++count;
        }
        bridge_forest.assign(count,{});
        for(int id=0;id<(int)edges.size();++id) if(bridge[id]) {
            auto [u,v]=edges[id]; u=component[u]; v=component[v];
            bridge_forest[u].push_back(v); bridge_forest[v].push_back(u);
        }
    }
};
} // namespace xk
