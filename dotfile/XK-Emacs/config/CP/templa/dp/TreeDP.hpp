#pragma once
#include "DPCommon.hpp"

namespace xk::dp {
namespace detail {
// Requires symmetric adjacency lists for a simple undirected tree. / 要求简单无向树的对称邻接表。
inline pair<vector<int>,vector<int>> tree_order(const vector<vector<int>>& graph,int root){
    int n=graph.size();if(root<0 || root>=n)throw invalid_argument("invalid tree root");
    vector<int> parent(n,-1),order{root};vector<bool> seen(n);seen[root]=true;size_t edges=0;
    for(const auto& row:graph){edges+=row.size();for(int v:row)if(v<0 || v>=n)throw out_of_range("tree vertex");}
    if(edges!=2*(size_t)(n-1))throw invalid_argument("expected a tree");
    for(size_t i=0;i<order.size();++i){int u=order[i];for(int v:graph[u])if(v!=parent[u]){
        if(seen[v])throw invalid_argument("cycle in tree");seen[v]=true;parent[v]=u;order.push_back(v);}}
    if((int)order.size()!=n)throw invalid_argument("disconnected tree");return {parent,order};
}
}
/** @brief Counts independent vertex sets of a nonempty tree (including the empty set), O(n).
 * 中文：统计非空树的独立点集方案数（包含空点集），O(n) 时间/空间，顶点从 0 开始。
 * @details graph is a symmetric undirected adjacency list; root defaults to 0, root parent is -1. Iterative traversal.
 * 中文：graph 为对称无向邻接表，默认 root=0、根父亲=-1，迭代遍历，无递归栈风险。 */
template<class Count> Count tree_independent_set_count(const vector<vector<int>>& graph,int root=0){
    auto [parent,order]=detail::tree_order(graph,root);int n=graph.size();vector<Count> no(n,Count(1)),yes(n,Count(1));
    for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;if(parent[u]!=-1){int p=parent[u];no[p]*=no[u]+yes[u];yes[p]*=no[u];}}
    return no[root]+yes[root];
}
/** @brief Counts connected k-vertex subsets containing root for all k<=limit; result[0]=0.
 * 中文：统计包含 root 的连通点集，返回各大小 k<=limit 的方案数，result[0]=0。
 * @details Nonempty undirected tree, size-limited subtree merges; O(n*min(n,limit)) arithmetic, O(n*min(n,limit)) worst-case space.
 * 中文：非空无向树，按子树大小截断合并；O(n*min(n,limit)) 次运算，最坏同阶空间；过大 k 的答案为 0。
 * Empty choice from a child is allowed, but a selected child subtree must contain that child.
 * 中文：可以跳过某棵子树，选择子树时必须包含其根；合并严格限制 i+j<=limit。 */
template<class Count> vector<Count> connected_subtree_counts(const vector<vector<int>>& graph,int limit,int root=0){
    detail::capacity(limit);auto [parent,order]=detail::tree_order(graph,root);int n=graph.size(),cap=min(limit,n);
    vector<Count> result((size_t)limit+1);if(!cap)return result;
    vector<vector<Count>> dp(n);
    for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;dp[u]={Count(0),Count(1)};
        for(int v:graph[u])if(parent[v]==u){int length=min(cap,(int)dp[u].size()+(int)dp[v].size()-2);vector<Count> next(length+1);
            for(int i=1;i<(int)dp[u].size();++i){next[i]+=dp[u][i];for(int j=1;j<(int)dp[v].size() && i+j<=cap;++j)next[i+j]+=dp[u][i]*dp[v][j];}
            dp[u].swap(next);vector<Count>().swap(dp[v]);
        }
    }
    copy(dp[root].begin(),dp[root].end(),result.begin());return result;
}
/** @brief Maximum weight of connected k-vertex subsets containing root; nullopt if unreachable, including k=0.
 * 中文：包含 root、恰好 k 个点的连通点集最大权值，nullopt 表示不可达，k=0 也不可达。
 * @details Same tree/count-size contracts and O(n*min(n,limit)) merge bound as connected_subtree_counts; weights may be negative.
 * 中文：树与规模约定、O(n*min(n,limit)) 合并界同 connected_subtree_counts，权值可负，溢出抛异常。 */
inline vector<optional<ll>> connected_subtree_max(const vector<vector<int>>& graph,const vector<ll>& weight,int limit,int root=0){
    detail::capacity(limit);if(weight.size()!=graph.size())throw invalid_argument("tree weight size mismatch");
    auto [parent,order]=detail::tree_order(graph,root);int n=graph.size(),cap=min(limit,n);
    vector<optional<ll>> result((size_t)limit+1);if(!cap)return result;vector<vector<optional<ll>>> dp(n);
    for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;dp[u]={nullopt,weight[u]};
        for(int v:graph[u])if(parent[v]==u){int length=min(cap,(int)dp[u].size()+(int)dp[v].size()-2);vector<optional<ll>> next(length+1);
            for(int i=1;i<(int)dp[u].size();++i)if(dp[u][i]){
                detail::maximize(next[i],*dp[u][i]);
                for(int j=1;j<(int)dp[v].size() && i+j<=cap;++j)if(dp[v][j])detail::maximize(next[i+j],detail::checked_add(*dp[u][i],*dp[v][j]));
            }dp[u].swap(next);vector<optional<ll>>().swap(dp[v]);
        }
    }copy(dp[root].begin(),dp[root].end(),result.begin());return result;
}
}
