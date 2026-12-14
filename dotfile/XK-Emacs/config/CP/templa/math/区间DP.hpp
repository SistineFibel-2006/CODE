#pragma once
#include "../base.hpp"

/**
 * @brief Cubic and Knuth-optimized interval dynamic programming helpers.
 * 中文：区间 DP 的 O(n^3) 和 Knuth 优化实现。
 * @details Pass cost(l,r); use Knuth optimization only when its quadrangle and monotonicity conditions hold.
 * 中文：传入 cost(l,r)；只有满足四边形不等式和决策单调性条件时才能使用 Knuth 优化。
 */
/**
 * @brief Knuth-optimized interval DP for a merge cost independent of split k.
 * 中文：适用于代价不依赖分割点 k 的 Knuth 优化区间 DP。
 * @details The recurrence is dp[l][r] = min(dp[l][k] + dp[k+1][r] + cost(l,r)).
 * 中文：状态转移为 dp[l][r] = min(dp[l][k] + dp[k+1][r] + cost(l,r))。
 * Requires the quadrangle inequality and monotone optimal split points.
 * 中文：要求满足四边形不等式，且最优分割点具有单调性。
 * Intervals are inclusive.
 * 中文：区间端点均为闭区间。 cost(l,r) supplies the merge cost.
 * 中文：区间端点均为闭区间；cost(l,r) 返回合并代价。
 */
template<class Cost>
vector<vector<ll>> knuth_interval_dp(int n, Cost cost, ll infinity = INF) {
    vector<vector<ll>> dp(n, vector<ll>(n, infinity));
    vector<vector<int>> opt(n, vector<int>(n));
    for (int i = 0; i < n; ++i) dp[i][i] = 0, opt[i][i] = i;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            int left = opt[l][r - 1];
            int right = min(r - 1, opt[l + 1][r]);
            for (int k = left; k <= right; ++k) {
                ll candidate = dp[l][k] + dp[k + 1][r] + cost(l, r);
                if (candidate < dp[l][r]) dp[l][r] = candidate, opt[l][r] = k;
            }
        }
    }
    return dp;
}

/**
 * @brief Standard cubic interval DP with the same recurrence as knuth_interval_dp.
 * 中文：使用与 knuth_interval_dp 相同转移式的标准 O(n^3) 区间 DP。
 * @details Use when Knuth optimization's conditions are not known to hold.
 * 中文：当无法确认满足 Knuth 优化条件时使用。
 * Intervals are inclusive.
 */
template<class Cost>
vector<vector<ll>> interval_dp(int n, Cost cost, ll infinity = INF) {
    vector<vector<ll>> dp(n, vector<ll>(n, infinity));
    for (int i = 0; i < n; ++i) dp[i][i] = 0;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            for (int k = l; k < r; ++k)
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + cost(l, r));
        }
    }
    return dp;
}
