# DP 模板与状态设计 / DP templates and state design

这些模板按你的 DP 系列主题整理，全部使用 `xk::dp`，不依赖外部算法库，支持 `insert.sh` 展开。原有的背包、数位、子序列、回退背包接口保留，并补充缺少的模型。
Templates follow the topics in your DP series, use namespace `xk::dp`, and expand through insert.sh without external algorithm libraries.

BM 的详细推导、跟踪和 DP 示例见 [../math/BM_GUIDE.md](../math/BM_GUIDE.md)。BM 不是所有 DP 的通用加速器：固定状态、固定线性转移的计数 DP 才能直接利用矩阵所保证的线性递推。
See the BM guide for the fixed-linear-transition criterion and a complete automaton example.

## 接口速查 / API reference

| 文件 | 接口与状态含义 / Interfaces and states | 复杂度与条件 / Complexity and conditions |
|---|---|---|
| [DPCommon.hpp](DPCommon.hpp) | 内部 optional 最值、ll 加乘溢出检查 / checked helpers | 不可达用 nullopt，不用可能参与运算的 INF / optional reachability |
| [Knapsack.hpp](Knapsack.hpp) | `knapsack_01/unbounded/bounded(items,C)`，dp[w] 恰好重量最优值；`knapsack_at_most(dp)` 取不超过容量最优值 | 正重量、价值可负；0/1 与完全 O(nC)，多重最优值二进制拆分 |
| [Knapsack.hpp](Knapsack.hpp) | `subset_sum_reachable(weights,C)` / `subset_sum_counts<Count>(weights,C)` | O(nC)，非负重量；0 重量计数会翻倍，不同下标物品分别计数 |
| [Knapsack.hpp](Knapsack.hpp) | `bounded_subset_sum_counts<Count>(items,C)`，items 为 `{正重量,数量}` | O(nC)，同一类型的多个副本不可区分，按余数滑窗；不使用二进制拆分计数 |
| [RollbackKnapsack.hpp](RollbackKnapsack.hpp) | `RollbackKnapsack<M> b(C); b.insert(w); b.erase(w); b.count(s);` | 每次 O(C)，w>0，重复物品分别计数；erase 必须已存在 |
| [SubsequenceDP.hpp](SubsequenceDP.hpp) | `lis_indices(a,strict)`、`distinct_subsequence_count<Count>(a)`、`matching_subsequence_count<Count>(text,pattern)`、`lcs_length(a,b)` | LIS O(n log n)；按内容去重 O(n log 字母表)；模式子序列与 LCS 为 O(nm) |
| [DigitDP.hpp](DigitDP.hpp) | `digit_dp_count<Count>(bound,states,initial,transition,accept)`；快捷 `digit_sum_divisible_count<Count>(bound,D,include_zero)` | O(位数×状态数×10)，十进制 bound 字符串，闭区间 [0,bound]，含前导零回调 |
| [IntervalDP.hpp](IntervalDP.hpp) | `deque_game_difference(a)`；`adjacent_merge_cost(weights)` | 双端取数 O(n²)/O(n)；非负石子 Knuth 合并 O(n²)/O(n²)；内部 [l,r) |
| [SubsetDP.hpp](SubsetDP.hpp) | `perfect_matching_count<Count>(allowed)`，mask 决定已匹配行数 | O(n2^n) 时间/O(2^n) 空间，n<=22，空矩阵答案 1 |
| [SubsetDP.hpp](SubsetDP.hpp) | `hamiltonian_min_cost(cost,start=-1,cycle=false)` | O(n²2^n)/O(n2^n)，n<=20；nullopt 为无边，负权可用，无解返回 nullopt；cycle 要指定 start |
| [SubsetDP.hpp](SubsetDP.hpp) | `subset_partition_max(group_score)` | O(3^n)/O(2^n)，组分数数组长 2^n，nullopt 禁止该组；空集最优值 0；实际常用 n<=16 |
| [SOSDP.hpp](SOSDP.hpp) | `subset_zeta/mobius(a)`、`superset_zeta/mobius(a)` | O(n2^n)，数组长 2^n；求和变换及其逆变换，与 O(3^n) 划分区别开 |
| [TreeDP.hpp](TreeDP.hpp) | `tree_independent_set_count<Count>(g,root)` | O(n)，统计独立点集，包含空集；非空无向树、对称邻接表 |
| [TreeDP.hpp](TreeDP.hpp) | `connected_subtree_counts<Count>(g,K,root)`；`connected_subtree_max(g,weights,K,root)` | 包含 root、恰好 k 点的连通子集计数/最大权；按真实子树大小截断，O(n min(n,K)) 运算，最坏同阶空间；k=0 不可选 |
| [DAGDP.hpp](DAGDP.hpp) | `dag_path_counts<Count>(g,source)`；`dag_shortest_paths(weighted_g,source)` | O(n+m) 拓扑分发，最短路允许负权，拒绝环；source 有一条长度 0 的路径 |
| [InsertionDP.hpp](InsertionDP.hpp) | `inequality_permutation_count<Count>(signs)` | O(n²)/O(n)，排列 0..n-1，n=signs.size()+1，signs 仅 '<'/'>' |
| [InsertionDP.hpp](InsertionDP.hpp) | `insertion_component_count<Count>(n,allow)`，逐个显露最小的元素并维护连续块 | O(n²)/O(n)，互异标签，allow(placed,new_blocks,joined) 过滤转移，空排列答案 1 |
| [AutomatonDP.hpp](AutomatonDP.hpp) | `automaton_count_prefix<Count>(edges,initial,accepting,terms)` | 返回长度 0..terms-1 的计数，O(terms×(状态数+边数))，每条边 `{to,weight}`，适合接 BM |
| [AutomatonDP.hpp](AutomatonDP.hpp) | `monotone_state_min_cost(n,states,cost)` | 耳 DP：阶段只能不下降、允许空阶段，O(n×states)/O(states)；cost(i,s) 为 optional<ll> |
| [OptimizationDP.hpp](OptimizationDP.hpp) | `weighted_lis_max(keys,weights,strict,require_nonempty)` | O(n log n)，默认严格递增且允许空集；权值可负，空输入且要求非空时 nullopt |
| [OptimizationDP.hpp](OptimizationDP.hpp) | `sliding_window_min_dp(cost,width)` | O(n)，dp[0]=0，dp[i]=cost[i-1]+min(dp[max(0,i-width)..i)) |

索引均从 0 开始，树根的父亲为 -1。计数型模板优先用模整数避免整数溢出；只使用加减乘的计数 DP 支持合数动态模数。使用期间不能更改模数。
Indices are zero-based; the parent of a tree root is -1. Counting operations without division support composite moduli, but the modulus must remain fixed during a computation.

## 背包与原地更新 / Knapsack and in-place updates

```cpp
#include "templa/dp/Knapsack.hpp"
auto exact=xk::dp::knapsack_01({{2,3},{3,4},{4,-1}},5);
// exact[5]=7, exact[1]=nullopt / 恰好装满与不可达
ll answer=xk::dp::knapsack_at_most(exact); // 7
```

0/1 背包容量倒序，因为转移必须读取上一层；完全背包容量正序，因为允许读取本层已选过当前物品的结果。是否能原地更新取决于依赖方向，不能仅凭“省一维”决定循环顺序。
0/1 updates read the previous layer, while unbounded updates deliberately read the current layer.

多重最优值可以二进制拆分，方案数通常不行。例如拆出的若干包可能以不同组合表示相同数量，从而重复计数；计数版使用按余数的滑动和。
Binary splitting preserves optima but can duplicate representations in counting problems.

## 区间和状压 / Intervals and subsets

```cpp
#include "templa/dp/IntervalDP.hpp"
#include "templa/dp/SubsetDP.hpp"
ll difference=xk::dp::deque_game_difference({10,80,90,30});
ll merge_cost=xk::dp::adjacent_merge_cost({10,20,30}); // 90
vector<vector<optional<ll>>> cost={
    {0,5,2},{5,0,4},{2,4,0}
};
auto path=xk::dp::hamiltonian_min_cost(cost);       // 6, 任意起点、不回起点
auto cycle=xk::dp::hamiltonian_min_cost(cost,0,true); // 11, 指定起点、回路
```

最短哈密顿路径和回路不是同一问题；模板用 cycle 明确区分。不能把“未访问”的集合状态和一个已经访问的起点混在一起。不可达必须与费用 0 区分。
Hamiltonian paths and cycles use distinct terminal conditions; unreachable is not the same as zero cost.

普通区间 DP/Knuth 自定义 cost 版本仍可用 [../math/区间DP.hpp](../math/区间DP.hpp)，但那个旧接口是闭区间。新 `adjacent_merge_cost` 固定为非负权石子合并，满足需要的单调性。
The legacy interval callback uses inclusive endpoints; the new specialized pile-merging helper uses half-open intervals.

SOS 求和变换利用每一位“加上去/去掉”的维度分离，把子集聚合降到 O(n2^n)；任意组得分的最优划分没有这种分离性，仍然需要 O(3^n) 的子集枚举。
Zeta transforms exploit separability; arbitrary partition optimization does not inherit their faster bound.

## 树上背包 / Tree knapsack

```cpp
#include "templa/math/ModInt.hpp"
#include "templa/dp/TreeDP.hpp"
using M=xk::ModInt998244353;
vector<vector<int>> g={{1,2},{0},{0}};
auto ways=xk::dp::connected_subtree_counts<M>(g,3,0);
// ways = {0,1,2,1}：必须包含根 0
auto best=xk::dp::connected_subtree_max(g,vector<ll>{5,-2,7},3,0);
// best[1]=5, best[2]=12, best[3]=10
```

父节点与孩子合并时，只允许 `i>=1`：当前连通块必须包含父节点；不选孩子对应直接保留旧 dp[i]；选孩子时 `j>=1`，且孩子方案必须包含孩子根。最后限制 `i+j<=K`，避免截断数组越界。
A selected child contribution must contain the child root, and merge loops must obey i+j<=K.

这里只按“选了多少个点”截断，因此能使用子树大小的配对分析得到 O(nK) 型总界；这不意味着任意带重量、额外维度的树上背包都自动是 O(nK)。
The bound relies on vertex-count subtree sizes, not on arbitrary weighted capacities or extra dimensions.

通用换根模板已在 [../graph/rereootingdp.hpp](../graph/rereootingdp.hpp)，入口是 `RerootingDP<...>::reroot()`。前后缀聚合要求结合律和单位元，不需要逆元；若题意对子节点无序，聚合通常还应对顺序不敏感。不要把幺半群与群混为一谈。
Prefix/suffix rerooting needs associativity and an identity, not inverses. Order invariance is a separate modeling requirement.

## 耳 DP 与固定自动机 / Monotone stages and automata

```cpp
#include "templa/dp/AutomatonDP.hpp"
vector<ll> a{0,2,1,4};
auto answer=xk::dp::monotone_state_min_cost(a.size(),5,[&](int i,int stage)->optional<ll>{
    ll x=a[i];
    if(stage==0 || stage==4)return x;            // 变成 0
    if(stage==1 || stage==3)return x==0?2:x%2;   // 变成正偶数
    return 1-x%2;                              // 变成正奇数
});
```

状态依次代表“0 段、正偶段、正奇段、正偶段、0 段”；允许跳过阶段，但不能向前一个阶段退回。这个模板是最小代价 DP，不能仅因为状态数固定就交给 BM；BM 所需的是固定的**线性**计数转移。
A finite-state minimum-cost DP is not automatically a linear counting recurrence suitable for BM.

## 插入 DP / Insertion DP

```cpp
#include "templa/math/ModInt.hpp"
#include "templa/dp/InsertionDP.hpp"
using M=xk::ModInt998244353;
wt(xk::dp::inequality_permutation_count<M>("<>")); // 2: 0,2,1 和 1,2,0
wt(xk::dp::insertion_component_count<M>(4,[](int,int,int){return true;})); // 24
```

相邻不等号的模板存末尾元素在已用元素里的排名 j，从 0 开始。加新末尾后，如果要求 `<`，旧末尾排名只能小于 j；若要求 `>`，旧末尾在插入前的排名须至少为 j。前缀和/后缀和让每层 O(i)。
The rank of the old last element determines which previous states can lead to a new last rank.

块数模板按标签从小到大显露最终排列：新元素连接 0/1/2 个旧块，选择数分别 j+1、2j、j-1；新块数 j+1-joined。`allow(placed,blocks,joined)` 只能依据这些保留信息及外部固定条件过滤，若约束还依赖块长度、端点值等，需要扩展状态。
The block-count interface is reusable only when its retained state is sufficient for the constraint.

## 常见限制 / Common pitfalls

- 最大权 LIS 的权值可负；“允许空子序列”与“必须非空”会有不同答案。模板提供显式选项。
- 子序列按**内容去重**和按**选择下标计数**是不同问题，用不同函数。
- 数位 DP 的 0 是否算入由 accept/ include_zero 决定，前导零的 transition 仍会调用。
- 计数 modint 模数固定；BM 请用域，通常是质数模数，不能把计数 DP 支持合数误解为 BM 也普遍支持。
- DP 维数提示状态规模，但不是任意算法的时间下界；稀疏化、代数或数据结构优化可能改变实际枚举量。
- 网站示例用来对照主题与建模；这里的实现重新处理了 0-index、空输入、负权、不可达和容量截断，并经过暴力对拍。

## 参考系列 / Series references

以下链接对应本次阅读的章节；本站示例只作主题与建模参考，不直接照搬其中的索引或代码。

- [DP-18 插入 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20-bo-ke-xue-%20DP-18%20-cha-ru-%20DP.html)
- [DP-17 耳/状态 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20-bo-ke-xue-%20DP-17%20-er-%20DP%20%EF%BC%88-zhuang-tai-%20DP%EF%BC%89.html)
- [DP-16 数位 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-16%20-shu-wei-%20DP.html)
- [DP-4 区间 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-4%20-qu-jian-%20DP.html)
- [DP-15 回退 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-15%20-hui-tui-%20DP.html)
- [DP-13&14 多维与 in-place DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-13%2614%20-duo-wei-%20DP%20in-place%20DP%20-you-hua.html)
- [DP-12 子序列 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-12%20-zi-xu-lie-%20DP.html)
- [DP-11 换根 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-11%20-huan-gen-%20DP.html)
- [DP-10 平方/树上背包 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-10%20%20-ping-fang-de-shu-xing-%20DP.html)
- [DP-9 树形 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-9%20%20-shu-xing-%20DP.html)
- [DP-7&8 分发型/接收型 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-7%268-%20%20-fen-fa-xing-%20-jie-shou-xing-%20DP.html)
- [DP-6 子集/SOS DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-6%20-%20SOS%20DP.html)
- [DP-5 Bit DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-5%20-%20Bit%20DP.html)
- [DP-1 部分和 DP](https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-1%20-%20-bu-fen-he-DP.html)
