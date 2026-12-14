#pragma once
#include "../base.hpp"

/**
 * @brief Disjoint-set union with a monoid aggregate stored per component.
 * 中文：并查集，并为每个连通块维护幺半群聚合值。
 * @details The op and identity are compile-time operations; set/get access component aggregates.
 * 中文：op 和单位元是编译期操作；通过 set/get 访问连通块聚合值。
 */
template<class S, auto op, auto e>
class UnionFindMonoid {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>,
                  "e must work as S()");
    int _n;
    std::vector<int> parent_or_size;
    std::vector<S> data;
public:
    UnionFindMonoid(int n = 0) : _n(n), parent_or_size(n, -1), data(n, e()) {}
    UnionFindMonoid(const std::vector<S>& a) : _n((int)a.size()), parent_or_size(a.size(), -1), data(a) {}
    
    /// @brief Returns the representative of a's component.
    /// 中文：返回 a 所属连通块的代表元。
    int leader(int a) {
        assert(0 <= a && a < _n);
        while (true) {
            const int b = parent_or_size[a];
            if (b < 0) return a;
            const int c = parent_or_size[b];
            if (c < 0) return b;
            a = parent_or_size[a] = c; // path halving
        }
    }
    bool is_leader(int a) const {
        assert(0 <= a && a < _n);
        return parent_or_size[a] < 0;
    }
    /// @brief Merges two components and returns the resulting leader.
    /// 中文：合并两个连通块并返回合并后的代表元。
    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        a = leader(a);
        b = leader(b);
        if (a == b) return a;
        if (-parent_or_size[a] < -parent_or_size[b]) swap(a, b);
        parent_or_size[a] += parent_or_size[b];
        parent_or_size[b] = a;
        data[a] = op(data[a], data[b]);
        return a;
    }
    /// @brief Returns whether a and b belong to the same component.
    /// 中文：判断 a 和 b 是否属于同一连通块。
    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }
    /// @brief Returns the size of a's component.
    /// 中文：返回 a 所属连通块的大小。
    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }
    /// @brief Returns the monoid aggregate for a's component.
    /// 中文：返回 a 所属连通块的幺半群聚合值。
    S get(int a) {
        assert(0 <= a && a < _n);
        return data[leader(a)];
    }
    /// @brief Replaces the aggregate for a's component with x.
    /// 中文：将 a 所属连通块的聚合值更新为 x。
    void set(int a, S x) {
        assert(0 <= a && a < _n);
        data[leader(a)] = x;
    }
};
