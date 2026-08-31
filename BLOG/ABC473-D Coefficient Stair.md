# ABC473-d Coefficient Stair

[D - Coefficient Stair](https://atcoder.jp/contests/abc473/tasks/abc473_d)

### **题目描述**

给定一个长度为 $N$ 的非负整数序列 $A = (A_1, A_2, \dots, A_N)$ 以及一个正整数 $K$。

将序列 $A$ 划分为 $k$ 个非空连续子序列 $(S_1, S_2, \dots, S_k)$。定义该划分方案的得分为：满足“元素和能被 $K$ 整除”的子序列 $S_i$ 的数量。

求在所有可能的划分方案中，能获得的最大得分。

```
N K
A_1 A_2 ... A_N
```

- $1 \le N \le 2 \times 10^5$
- $1 \le K \le 10^9$
- $0 \le A_i < K$

### 题解

连续子数组 $A[l \dots r]$ 的元素和能够被 $K$ 整除，当且仅当该段两端的前缀和模 $K$ 余数相同，即：

$$P[r] \equiv P[l-1] \pmod K$$

因此，寻找分割方案等价于寻找若干对**余数相同**的前缀和位置进行配对。

我们设 $dp[i]=$ 前 $i$ 个元素划分为满足条件的子数组时，能获得的**最大得分**。

- **转移**：对于第 $i$ 个元素（前缀和余数为 $rem = P[i] \bmod K$），有两种决策：

  1. 不形成新得分：直接继承前一个位置的最大值。

     $$dp[i] = dp[i-1]$$

  2. 形成 1 分：找到历史中**同余**且能够带来最大得分的前缀和位置 $j$（使得 $P[j] \bmod K = rem$）。

     $$dp[i] = \max_{P[j] \bmod K = rem} (dp[j]) + 1$$

$$dp[i] = \max\Big(dp[i-1], \max_{j < i 且 P[j] = P[i]}(dp[j]) + 1\Big)$$

实时维护**历史出现过的每种余数所对应的最大 DP 值**。

其实这个题，和 LIS 

```cpp
int @N; ll @K;
VLL A(N); rd(A(N));
unordered_map<ll, int> f;
f[0] = 0;

ll now = 0, nowf = 0;

rep(i, N) {
	(now += A[i]) %= K;
	int nxtf = nowf;
	if(f.find(now) != f.end())
		nxtf >?= f[now] + 1;
	nowf = nxtf;
	if(f.find(now) == f.end())
		f[now] = nowf;
	else f[now] >?= nowf;
}

wt(nowf);
```

