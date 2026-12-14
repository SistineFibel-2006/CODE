#pragma once
#include "../base.hpp"
namespace xk {
/** @brief Parent/depth arrays and traversal order for an unweighted tree or forest.
 * 中文：无权树或森林的父节点、深度和遍历序。
 * @details Vertices use [0,n); parent[root]=-1. Components after the requested root are also visited.
 * 中文：顶点编号为 [0,n)，根的 parent 为 -1；指定根所在分量之后也会遍历其他分量。 */
struct TreeInfo {
    vector<int> parent,depth,order,subtree_size;
    template<class Graph> explicit TreeInfo(const Graph& g,int root=0) {
        int n=(int)g.size();parent.assign(n,-1);depth.assign(n,-1);subtree_size.assign(n,1);
        if(n==0) return;
        auto visit=[&](int s){
            depth[s]=0; vector<int> st{s};
            while(!st.empty()) {int u=st.back();st.pop_back();order.push_back(u);
                for(int v:g[u]) if(depth[v]==-1){parent[v]=u;depth[v]=depth[u]+1;st.push_back(v);}}
        };
        visit(root);for(int u=0;u<n;++u) if(depth[u]==-1) visit(u);
        for(int i=n-1;i>=0;--i){int u=order[i];if(parent[u]!=-1) subtree_size[parent[u]]+=subtree_size[u];}
    }
    /// @brief Restores the root-to-v path in the rooted forest.
    /// 中文：还原所在树的根到 v 的路径。
    vector<int> root_path(int v) const {vector<int> path;for(;v!=-1;v=parent[v])path.push_back(v);reverse(path.begin(),path.end());return path;}
};
/** @brief Returns all centroids of a connected unweighted tree in O(n).
 * 中文：在线性时间内返回一棵连通无权树的所有重心。 */
template<class Graph> vector<int> tree_centroids(const Graph& g) {
    int n=(int)g.size();if(!n)return {};TreeInfo info(g);vector<int> result;
    for(int u=0;u<n;++u){int largest=n-info.subtree_size[u];for(int v:g[u])if(info.parent[v]==u)largest=max(largest,info.subtree_size[v]);if(largest<=n/2)result.push_back(u);}
    return result;
}
/** @brief Returns a diameter path of a connected unweighted tree in O(n); length in edges is path.size()-1.
 * 中文：在线性时间内返回连通无权树的一条直径路径，边数为 path.size()-1；空树返回空数组。 */
template<class Graph> vector<int> tree_diameter(const Graph& g) {
    if(g.size()==0)return {};TreeInfo first(g);
    int a=(int)(max_element(first.depth.begin(),first.depth.end())-first.depth.begin());TreeInfo second(g,a);
    int b=(int)(max_element(second.depth.begin(),second.depth.end())-second.depth.begin());return second.root_path(b);
}
} // namespace xk
