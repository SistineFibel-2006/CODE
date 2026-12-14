#pragma once
#include "../base.hpp"

/**
 * @brief Ford-Fulkerson, Dinic, and min-cost max-flow implementations.
 * 中文：包含 Ford-Fulkerson、Dinic 和最小费用最大流实现。
 * @details Capacities are nonnegative; min-cost flow uses successive shortest augmenting paths.
 * 中文：容量必须非负；最小费用流使用逐次最短增广路算法。
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <queue>
using namespace std;

template<class T>
using vi = vector<T>;

template<class T>
using vii = vector<vi<T>>;

template<class T>
using viii = vector<vii<T>>;

// NAMIDAIRO custom flow library.
// 中文：NAMIDAIRO 自编的网络流模板。
/** @brief Ford-Fulkerson max flow for small or medium integer-capacity graphs.
 * 中文：适用于小规模或中等规模整数容量图的 Ford-Fulkerson 最大流。
 */
struct FF {
    struct edge {
        int to, rev, cost;
        edge(int t = 0, int r = 0, int c = 0) : to(t), rev(r), cost(c){}
    };

    int n;
    vii<edge> to;

    FF(int n_) : n(n_), to(n_){}

    /// @brief Adds a directed edge v->u with capacity cost.
    /// 中文：添加一条从 v 到 u、容量为 cost 的有向边。
    void addedge(int v, int u, int cost) {
        int sv = (int)to[v].size();
        int su = (int)to[u].size();

        to[v].push_back({ u, su, cost });
        to[u].push_back({ v, sv, 0 });
    }

    int dfs(int v, int t, int f, vi<bool> &visited) {
        if (v == t) return f;
        visited[v] = true;
        for (edge &nv : to[v]) {
            if (visited[nv.to] || nv.cost == 0) continue;
            int res = dfs(nv.to, t, min(f, nv.cost), visited);
            if (res > 0) {
                nv.cost -= res;
                to[nv.to][nv.rev].cost += res;
                return res;
            }
        }
        return 0;
    }

    /// @brief Returns the maximum flow from s to t.
    /// 中文：返回从 s 到 t 的最大流量。
    int maxflow(int s, int t) {
        int res = 0, flow = 0;
        do {
            flow = 1e9;
            vi<bool> visited(n);
            flow = dfs(s, t, flow, visited);
            res += flow;
        } while (flow);
        return res;
    }

};

/** @brief Dinic maximum flow implementation with integer capacities.
 * 中文：使用整数容量的 Dinic 最大流实现。
 */
struct Dinic {
    struct edge {
        int to, rev; ll cap;
        edge(int t = 0, int r = 0, ll c = 0) : to(t), rev(r), cap(c) {}
    };

    int n;
    vii<edge> to;
    vi<int> iter;
    vi<int> dist;

    Dinic(int n_ = 0) : n(n_), to(n_), iter(n_), dist(n_) {}

    /// @brief Adds a directed edge u->v with capacity cap.
    /// 中文：添加一条从 u 到 v、容量为 cap 的有向边。
    void addedge(int u, int v, ll cap) {
        int su = (int)to[u].size();
        int sv = (int)to[v].size();
        to[u].push_back({ v, sv, cap });
        to[v].push_back({ u, su, 0 });
    }

    void bfs(int s) {
        dist.assign(n, -1);
        dist[s] = 0;
        queue<int> q;
        q.push(s);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (edge& nv : to[v]) {
                if (dist[nv.to] >= 0 || nv.cap == 0) continue;
                dist[nv.to] = dist[v] + 1;
                q.push(nv.to);
            }
        }
    }

    ll dfs(int v, int t, ll f = 1e18) {
        if (v == t) return f;
        int sv = (int)to[v].size();
        for (int& i = iter[v]; i < sv; i++) {
            edge& nv = to[v][i];
            if (dist[nv.to] <= dist[v] || nv.cap == 0) continue;
            ll nf = dfs(nv.to, t, min(f, nv.cap));
            if (nf > 0) {
                nv.cap -= nf;
                to[nv.to][nv.rev].cap += nf;
                return nf;
            }
        }
        return 0;
    }

    /// @brief Returns the maximum flow from s to t.
    /// 中文：返回从 s 到 t 的最大流量。
    ll maxflow(int s, int t) {
        ll res = 0, flow = 0;
        while (true) {
            bfs(s);
            if (dist[t] < 0) break;
            iter.assign(n, 0);
            while (flow = dfs(s, t)) res += flow;
        }
        return res;
    }
};


/** @brief Successive-shortest-path min-cost flow implementation.
 * 中文：基于逐次最短增广路的最小费用流实现。
 */
struct MCF {
private:
    const long long inf = 1e18;
    vector<long long> dist;       // 最短距离（经过势能修正后的费用）
    vector<int> pv, pe;      // 前驱顶点、前驱边    

public:
    struct edge {
        int to, rev; long long cap, cost;
        edge(int t = 0, int r = 0, long long ca = 0, long long co = 0)
            : to(t), rev(r), cap(ca), cost(co) {}
    };

    struct pii {
        long long d; int v; // d：当前最短距离（费用） v：当前顶点编号
        pii(long long d_ = 0, int v_ = 0) : d(d_), v(v_) {}

        bool operator<(const pii& other) const {
            if (d != other.d) return d < other.d;
            return v < other.v;
        }

        bool operator>(const pii& other) const {
            if (d != other.d) return d > other.d;
            return v > other.v;
        }
    };

    int n;
    vector<vector<edge>> to;
    vector<long long> pot;        // 势能（用于将带负边的最短路转化为非负边）

    MCF(int n_ = 1) : n(n_), to(n_), pot(n_), dist(n_), pv(n_), pe(n_) {}

    /// @brief Adds a directed edge with capacity cap and per-unit cost cost.
    /// 中文：添加一条容量为 cap、单位费用为 cost 的有向边。
    void addedge(int u, int v, long long cap, long long cost) {
        int su = (int)to[u].size();
        int sv = (int)to[v].size();
        to[u].push_back({ v, sv, cap, cost });
        to[v].push_back({ u, su, 0, -cost });
    }

    // Sends f units from s to t at minimum cost; returns -1 if that flow is impossible.
    // 中文：以最小费用从 s 向 t 发送 f 单位流量；若无法送满则返回 -1。
    /// @brief Sends up to f units from s to t and returns the minimum total cost.
    /// 中文：从 s 向 t 发送至多 f 单位流量，并返回最小总费用。
    long long mincostflow(int s, int t, long long f) {
        long long res = 0;
        pot.assign(n, 0);
        while (f) {
            priority_queue<pii, vector<pii>, greater<pii>> pq;
            dist.assign(n, inf);
            dist[s] = 0;
            pq.push({ 0, s });
            while (!pq.empty()) {
                pii elem = pq.top();
                pq.pop();
                if (dist[elem.v] < elem.d) continue;
                int sv = (int)to[elem.v].size();
                for (int i = 0; i < sv; i++) {
                    edge& nv = to[elem.v][i];
                    if (nv.cap == 0 || dist[nv.to] + pot[nv.to] <= dist[elem.v] + pot[elem.v] + nv.cost) continue;
                    dist[nv.to] = dist[elem.v] + pot[elem.v] - pot[nv.to] + nv.cost;
                    pv[nv.to] = elem.v;
                    pe[nv.to] = i;
                    pq.push({ dist[nv.to], nv.to });
                }
            }

            if (dist[t] == inf) return -1; //流せる最小費用流が存在しない

            for (int v = 0; v < n; v++) pot[v] += dist[v];

            long long nf = f;
            for (int v = t; v != s; v = pv[v]) nf = min(nf, to[pv[v]][pe[v]].cap);
            f -= nf;
            res += nf * (pot[t] - pot[s]); //pot[s] = 0で不要だがポテンシャルを明確化する
            for (int v = t; v != s; v = pv[v]) {
                edge& nv = to[pv[v]][pe[v]];
                nv.cap -= nf;
                to[v][nv.rev].cap += nf;
            }
        }
        return res;
    }
};

