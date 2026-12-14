#pragma once
#include "../base.hpp"

/**
 * @brief Linear basis over XOR for nonnegative integers.
 * 中文：适用于非负整数的异或线性基。
 * @details Supports insertion, rank, membership, and extremal xor queries.
 * 中文：支持插入、求秩、判定可表示性，以及异或最大值和最小值查询。
 */
template<class T = ll, int LOG = 62>
struct LinearBasis {
    T p[LOG + 1]{}; int rk = 0;
    // Insertion returns true iff x is independent of the current basis (rank increases).
    // 中文：插入 x；当 x 与当前线性基无关时返回 true（秩增加），否则返回 false。
    /// @brief Inserts x; returns true exactly when the basis rank increases.
    /// 中文：插入 x；当且仅当线性基的秩增加时返回 true。
    bool insert(T x) {
        for (int i = LOG; i >= 0; --i) {
            if (!(x >> i & 1)) continue;
            if (!p[i]) {
                p[i] = x;
                ++rk;
                return true;
            }
            x ^= p[i];
        }
        return false;
    }
    // Checks whether x can be represented as the xor of basis vectors.
    // 中文：判断 x 能否由线性基中的向量异或表示。
    bool contain(T x) const { 
        for (int i = LOG; i >= 0; --i) {
            if (!(x >> i & 1)) continue;
            if (!p[i]) return false;
            x ^= p[i];
        }
        return true;
    }
    // Returns the maximum value obtainable by x xor a subset of basis vectors.
    // 中文：返回 x 与若干基向量异或后能得到的最大值。
    T qmax(T x = 0) const {
        for (int i = LOG; i >= 0; --i)
            x = max(x, x ^ p[i]);
        return x;
    }
    void normalize() {
        for (int i = 0; i <= LOG; ++i) {
            if (!p[i]) continue;
            for (int j = i - 1; j >= 0; --j) {
                if (p[i] >> j & 1)
                    p[i] ^= p[j];
            }
        }
    }
    // Returns the k-th smallest representable value; there are 2^rk values and kth(0) is 0.
    // 中文：返回第 k 小的可表示值；共有 2^rk 个值，kth(0) 为 0。
    T kth(ull k) {
        normalize();
        vector<T> v;
        for (int i = 0; i <= LOG; ++i)
            if (p[i]) v.push_back(p[i]);
        if (rk < 64 && k >= (1ULL << rk))
            return -1;
        T res = 0;
        for (int i = 0; i < (int)v.size(); ++i)
            if (k >> i & 1)
                res ^= v[i];
        return res;
    }
    // Returns the smallest nonzero value obtainable by xor.
    // 中文：返回能够通过异或得到的最小非零值。
    T qmin() const { 
        // The lowest pivot already gives the smallest nonzero representable value.
        // 中文：最低主元已经是最小非零可表示值，不必修改基。
        for (int i = 0; i <= LOG; ++i)
            if (p[i]) return p[i];
        return 0;
    }
    // Merges all vectors from another basis into this basis.
    // 中文：将另一个线性基中的向量合并到当前线性基。
    void merge(const LinearBasis& b) { 
        for (int i = LOG; i >= 0; --i)
            if (b.p[i]) insert(b.p[i]);
    }
    void clear() {
        fill(p, p + LOG + 1, 0);
        rk = 0;
    }
};
