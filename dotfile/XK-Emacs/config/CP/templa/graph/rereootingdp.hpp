#pragma once
#include "../base.hpp"

/**
 * @brief Rerooting DP that computes an answer for every root of a tree.
 * 中文：树上换根 DP，为每个可能的根计算答案。
 * @details Add edges, then call reroot(root); callbacks define merge, edge extension, and root aggregation.
 * 中文：添加树边后调用 reroot(root)；回调函数分别定义合并、跨边转移和根节点聚合。
 */
/**
 * @brief Computes a tree DP answer for every possible root.
 * 中文：计算树以每个顶点为根时的 DP 答案。
 * @tparam E Directed edge contribution type; @tparam V Vertex answer type.
 * 中文：E 是有向边贡献类型；V 是顶点答案类型。
 * @tparam merge_op Associative operation E(E,E), with identity e_op().
 * 中文：merge_op 是满足结合律的 E(E,E) 运算，单位元由 e_op() 给出。
 * @tparam extend_op Maps a vertex value across an edge: V(V,int).
 * 中文：extend_op 将顶点值沿边转移，函数形式为 V(V,int)。
 * @tparam add_root_op Combines adjacent contributions at a vertex: V(E,int).
 * 中文：add_root_op 在顶点处合并相邻边贡献，形式为 V(E,int)。
 * @details Add all tree edges, then call reroot(root). The final int argument
 * 中文：添加所有树边后调用 reroot(root)。回调中的最后一个 int 参数是
 * to edge callbacks is the edge label passed to add_edge; defaults to zero.
 */
template <class E, class V, E (*merge_op)(E, E), E (*e_op)(),
          E (*extend_op)(V, int), V (*add_root_op)(E, int)>
struct RerootingDP {
    struct Edge { int to, idx, rev; };
    int n;
    vector<vector<Edge>> g;
    vector<vector<E>> dp;
    vector<V> ans;

    explicit RerootingDP(int n) : n(n), g(n), dp(n), ans(n) {}

    /// @brief Adds an undirected tree edge with an optional user label.
    /// 中文：添加一条无向树边，并可选指定用户边标签。
    void add_edge(int u, int v, int idx = 0) {
        int ui = g[u].size(), vi = g[v].size();
        g[u].push_back({v, idx, vi});
        g[v].push_back({u, idx, ui});
        dp[u].push_back(e_op());
        dp[v].push_back(e_op());
    }

    /** @brief Returns the DP answer for every vertex when the tree is rooted at it.
     * 中文：返回以每个顶点为根时对应的 DP 答案。 */
    vector<V> reroot(int root = 0) {
        if (n == 0) return {};
        vector<int> parent(n, -1), parent_edge(n, -1), order;
        order.reserve(n);
        order.push_back(root);
        parent[root] = root;
        for (int at = 0; at < (int)order.size(); ++at) {
            int u = order[at];
            for (int i = 0; i < (int)g[u].size(); ++i) {
                int v = g[u][i].to;
                if (v == parent[u]) continue;
                parent[v] = u;
                parent_edge[v] = g[u][i].rev;
                order.push_back(v);
            }
        }

        // Bottom-up: calculate each subtree contribution toward its parent.
        // 中文：自底向上计算每个子树向其父节点传递的贡献。
        for (int oi = (int)order.size() - 1; oi > 0; --oi) {
            int u = order[oi], p = parent[u];
            E acc = e_op();
            for (int i = 0; i < (int)g[u].size(); ++i)
                if (i != parent_edge[u]) acc = merge_op(acc, dp[u][i]);
            int edge_to_parent = parent_edge[u];
            dp[p][g[u][edge_to_parent].rev] =
                extend_op(add_root_op(acc, u), g[u][edge_to_parent].idx);
        }

        // Top-down: prefix/suffix products give every child the contribution
        // 中文：自顶向下利用前后缀聚合，为每个子节点计算来自
        // from all its siblings and its parent in linear total time.
        for (int u : order) {
            int m = g[u].size();
            vector<E> prefix(m + 1, e_op()), suffix(m + 1, e_op());
            for (int i = 0; i < m; ++i) prefix[i + 1] = merge_op(prefix[i], dp[u][i]);
            for (int i = m; i-- > 0;) suffix[i] = merge_op(dp[u][i], suffix[i + 1]);
            ans[u] = add_root_op(prefix[m], u);
            for (int i = 0; i < m; ++i) {
                int v = g[u][i].to;
                if (parent[v] != u) continue;
                E other = merge_op(prefix[i], suffix[i + 1]);
                dp[v][g[u][i].rev] = extend_op(add_root_op(other, u), g[u][i].idx);
            }
        }
        return ans;
    }
};
