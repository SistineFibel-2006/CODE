#pragma once
#include "../base.hpp"

/**
 * @brief Weighted and unweighted adjacency-list helpers with common shortest-path routines.
 * 中文：加权/无权邻接表工具及常见最短路算法。
 * @details Graph input helpers support 0-based or 1-based input through template arguments.
 * 中文：图输入模板参数可选择 0-based 或 1-based 编号。
 */
struct WeightedEdge{
    ll to, cost;
    WeightedEdge(){}
    WeightedEdge(ll to, ll cost): to(to), cost(cost){}
    operator ll() const { return to; }
};
struct WeightedGraph{
    using E = WeightedEdge;
    vector<vector<E>> g;
    WeightedGraph(){}
    WeightedGraph(ll n): g(n){}
    vector<E>& operator[](ll at){ return g[at]; }
    operator vector<vector<E>>&(){ return g; }
    auto begin() const { return g.cbegin(); }
    auto end() const { return g.cend(); }
    ll size() const { return g.size(); }
    const vector<E>& operator[](ll at) const { return g[at]; }
    operator const vector<vector<E>>&() const { return g; }
    void resize(ll a){ g.resize(a); }
    /// @brief Adds an undirected edge with the given cost.
    /// 中文：添加一条指定边权的无向边。
    void add_edge(ll a, ll b, ll cost){
        g[a].emplace_back(b, cost);
        g[b].emplace_back(a, cost);
    }
    /// @brief Adds a directed edge from from to to.
    /// 中文：添加一条从 from 指向 to 的有向边。
    void add_directed_edge(ll from, ll to, ll cost){
        g[from].emplace_back(to, cost);
    }
    template<ll start_index = 1, bool directed = false> void input_graph(ll m){
        while(m--){
            ll a, b, c;
            scanf("%lld%lld%lld", &a, &b, &c);
            a -= start_index;
            b -= start_index;
            g[a].emplace_back(b, c);
            if(!directed) g[b].emplace_back(a, c);
        }
    }
    template<ll start_index = 1> void input_tree(ll n){ input_graph<start_index>(n - 1); }
};

struct UnWeightedEdge{
    ll to;
    static constexpr ll cost = 1;
    UnWeightedEdge(){}
    UnWeightedEdge(ll to): to(to){}
    operator ll() const { return to; }
};
struct UnWeightedGraph{
    using E = UnWeightedEdge;
    vector<vector<E>> g;
    UnWeightedGraph(){}
    UnWeightedGraph(ll n): g(n){}
    vector<E>& operator[](ll at){ return g[at]; }
    operator vector<vector<E>>&(){ return g; }
    auto begin() const { return g.cbegin(); }
    auto end() const { return g.cend(); }
    ll size() const { return g.size(); }
    const vector<E>& operator[](ll at) const { return g[at]; }
    operator const vector<vector<E>>&() const { return g; }
    void resize(ll a){ g.resize(a); }
    /// @brief Adds an undirected unit-cost edge.
    /// 中文：添加一条边权为 1 的无向边。
    void add_edge(ll a, ll b){
        g[a].emplace_back(b);
        g[b].emplace_back(a);
    }
    void add_directed_edge(ll from, ll to){
        g[from].emplace_back(to);
    }
    template<ll start_index = 1, bool directed = false> void input_graph(ll m){
        while(m--){
            ll a, b;
            scanf("%lld%lld", &a, &b);
            a -= start_index;
            b -= start_index;
            g[a].emplace_back(b);
            if(!directed) g[b].emplace_back(a);
        }
    }
    template<ll start_index = 1> void input_tree(ll n){ input_graph<start_index>(n - 1); }
};

/** @brief Returns shortest path distances from start in a nonnegative weighted graph.
 * 中文：返回非负权图中从 start 出发的最短路距离。 */
template<class Graph> vector<ll> Dijkstra(const Graph& g, ll start){
    vector<ll> cost(g.size(), LINF);
    vector<bool> used(g.size());
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> q;
    cost[start] = 0;
    q.emplace(0, start);
    while(q.size()){
        ll at = q.top().second;
        q.pop();
        if(used[at]) continue;
        used[at] = 1;
        for (const auto& edge : g[at])
            if(chmin(cost[edge.to], cost[at] + edge.cost)) q.emplace(cost[edge.to], edge.to);
    }
    return cost;
}

/** @brief Returns unweighted shortest path lengths from start by breadth-first search.
 * 中文：使用广度优先搜索返回从 start 出发的无权最短路长度。 */
vector<ll> BFS(const UnWeightedGraph& g, ll start){
    vector<ll> cost(g.size(), LINF);
    queue<ll> q;
    cost[start] = 0;
    q.push(start);
    while(q.size()){
        ll at = q.front();
        q.pop();
        for (const auto& edge : g[at])
            if(chmin(cost[edge.to], cost[at] + 1)) q.push(edge.to);
    }
    return cost;
}

/** @brief Returns all-pairs shortest path distances using Floyd-Warshall.
 * 中文：使用 Floyd-Warshall 算法返回所有点对最短路距离。 */
template<class Graph> vector<vector<ll>> WarshallFloyd(const Graph& g){
    ll n = g.size();
    vector<vector<ll>> cost(n, vector<ll>(n, LINF));
    for(ll i = 0; i < n; i++) cost[i][i] = 0;
    for(ll i = 0; i < n; i++) for(auto& j : g[i]) cost[i][j] = j.cost;
    for(ll k = 0; k < n; k++) for(ll i = 0; i < n; i++) for(ll j = 0; j < n; j++) chmin(cost[i][j], cost[i][k] + cost[k][j]);
    return cost;
}
