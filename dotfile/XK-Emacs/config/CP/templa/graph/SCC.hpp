#pragma once
#include "../base.hpp"

namespace xk {
/** @brief Iterative Kosaraju SCC, O(n+m), zero-based vertices and topologically ordered component IDs.
 * 中文：迭代版 Kosaraju 强连通分量，O(n+m)，顶点及分量编号从 0 开始，分量按拓扑序编号。
 * @details If u->v crosses components then id[u]<id[v]. Rebuild after adding edges.
 * 中文：跨分量边 u->v 满足 id[u]<id[v]；添加边后须重新 build()。 */
struct SCC {
    vector<vector<int>> adj,rev,groups;
    vector<int> id;
    explicit SCC(int n=0):adj(n),rev(n){}
    /// @brief Adds directed edge u->v. / 添加有向边 u->v。
    void add_edge(int u,int v){assert(u>=0 && u<(int)adj.size() && v>=0 && v<(int)adj.size());adj[u].push_back(v);rev[v].push_back(u);}
    /// @brief Returns component count, updating id/groups; safe to repeat, no recursive DFS.
    /// 中文：更新 id/groups 并返回分量数，可重复执行，无递归 DFS。
    int build(){
        int n=adj.size();vector<char> seen(n);vector<int> order;order.reserve(n);
        for(int s=0;s<n;++s)if(!seen[s]){
            vector<pair<int,size_t>> stack{{s,0}};seen[s]=1;
            while(!stack.empty()){
                int u=stack.back().first;size_t& i=stack.back().second;
                if(i==adj[u].size()){order.push_back(u);stack.pop_back();continue;}
                int v=adj[u][i++];if(!seen[v]){seen[v]=1;stack.emplace_back(v,0);}
            }
        }
        id.assign(n,-1);groups.clear();
        for(auto it=order.rbegin();it!=order.rend();++it)if(id[*it]==-1){
            int component=groups.size();groups.emplace_back();vector<int> stack{*it};id[*it]=component;
            while(!stack.empty()){int u=stack.back();stack.pop_back();groups.back().push_back(u);
                for(int v:rev[u])if(id[v]==-1){id[v]=component;stack.push_back(v);}}
        }
        return groups.size();
    }
};
}
