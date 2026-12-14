# 独立竞赛模板指南 / Standalone competitive-programming templates

本目录仅依赖 C++20 标准库和项目内头文件，不需要 ACL，也不使用 `bits/stdc++.h`。`aclibrary/` 已移除；原有字符串、数论、卷积与 FPS 的外部依赖已替换。新增实现使用 `xk` 命名空间，旧模板保留原入口方便迁移。
This directory uses C++20 and project-local headers only. The vendored library has been removed; strings, number theory, convolution and FPS now use local implementations. New code uses namespace `xk`; legacy APIs remain available.

## 引入、运行与提交 / Include, run and submit

```cpp
#include "templa/common.hpp"
#include "templa/ds/SparseTable.hpp"
signed main() {
    INT(n, q);
    VEC(ll, a, n);
    SparseTable<ll> st(a);
    while (q--) { INT(l, r); wt(st.query(l, r)); }
}
```

```bash
bash run.sh                 # 编译运行 std.cpp；输入 in.txt、输出 out.txt，debug 在终端
bash insert.sh              # 递归展开 std.cpp 的项目头文件，生成 submit.cpp
bash stress.sh              # 对拍参数与约定见根目录 README.local.md
python3 tests/check_standalone.py  # 独立头文件编译、回归及展开验证
```

代码示例中的 `a/n/u/v/l/r` 表示调用者已有的数组、规模、顶点与区间。模板表格中的短代码是函数内用法片段；以对应行头文件为入口。函数模板若仅接收 `vector<T>`，传 `V<T>` 时用 `a.as_vector()`；构造函数显式写元素类型通常可直接传入 V。
Table snippets are function-body usage examples; include the header in the same row. For vector-based function template deduction, use `a.as_vector()` when the input is a `V<T>`.

## 基础约定 / Conventions

- 下标通常为 **0-index**，常规区间为 **[l,r)**。二维矩形、区间 DP 等例外在各行注明。 / Usually zero-based and half-open; exceptions are documented below.
- 字符串普通节点从 0 编号，虚根 `ROOT=-1`，PAM 辅助根 `ODD_ROOT=-2`，缺失 `NONE=-3`；负数不能作数组下标。普通图的顶点仍为 `[0,n)`，树父亲缺失为 -1。 / String roots are virtual; ordinary graph vertices remain zero-based.
- 新模整数 `xk::StaticModInt<M>` / `xk::DynamicModInt<Id>` 不预分配阶乘表，可与 FPS、组合数共用。动态模数变化后重建数值及缓存。 / New modints are lightweight; rebuild values and caches after changing a runtime modulus.
- 浮点几何的 EPS 用于几何判定，不能拿带 EPS 的不严格比较器直接排序。 / Geometric tolerance is not a sorting comparator.
- `assert` 检查在 `NDEBUG` 下关闭。运算合法性、溢出边界、图的结构等仍由调用者保证。 / Assertions disappear with NDEBUG; honor documented preconditions.
- “独立”指没有外部库依赖，并非把互斥的旧模板全部 include 到同一文件；互斥列表见文末。 / Standalone means no external dependency, not that alternative legacy implementations can all coexist.

## 基础与模整数 / Base and modular types

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [base.hpp](base.hpp) | 标准头、ll/i128、rep/rrep、读写、黄色 debug；`VEC(ll,a,n); dbg(a); wt(a);`。`sum(a)`、`sum(a,n)`、`sum(a,l,r)` 以 ll 累加，现为函数而非宏，避免冲突 BIT::sum。 / Base utilities and I/O. |
| [vec.hpp](vec.hpp) | `vec<int> a{3,1}; a().sort(); a.push(4);`；`a(l,r)` 为视图，`a(i)` 为迭代器；`a.as_vector()` 零拷贝引用，值转换复制，右值访问移出。 / Vector wrapper and views. |
| [common.hpp](common.hpp) | `xk::cumsum(a)`、`xk::coordinate_compress(a)`、`xk::binary_search(check,ok,ng)`、LB/UB 等；二分 check 须单调，前缀和输出长 n+1。 / Prefix sums, compression, search and helpers. |
| [math/ModInt.hpp](math/ModInt.hpp) | 推荐入口：`using M=xk::StaticModInt<998244353>; M x=3; x.pow(10); x.inv();`；动态为 `xk::DynamicModInt<0>::set_mod(p)`。模数正 int，逆元要求互质；不可逆抛异常。 / Recommended lightweight modular types. |
| [modint.hpp](modint.hpp) | 旧入口 `mm`、`mod=998244353`；`mm x=3; auto y=x.pow(10);`，数值用 `.x`，除法只用于非零值。 / Legacy fixed-prime type. |
| [Comb.hpp](Comb.hpp) | `Comb c(N); auto x=c.C(n,k);`，模数 998244353，`0<=n<=N<mod`；内部定义 mm，不能与 modint.hpp 同时引入。 / Legacy factorial combinatorics. |
| [static_modint.hpp](static_modint.hpp) | 旧 `static_modint<M>`，全局 `mint` 默认 998244353；`mint x=2; x.val(); comb(n,k);`。有两张各 2e7+1 的全局表并在启动时构建，约 160MB；轻量场景用 math/ModInt.hpp。 / Legacy type with eager large factorial tables. |
| [dynamic_modint.hpp](dynamic_modint.hpp) | 旧 `dynamic_modint<id>` / `mint`；先 `mint::set_mod(p)`，纯算术无需 `prepare_factorial()`。该函数构建固定 2e7 表，要求所有阶乘可逆；用 xk::Combinatorics 可自选规模。 / Legacy runtime type and optional large tables. |

## 数据结构 / Data structures

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [ds/BIT.hpp](ds/BIT.hpp) | `BIT b(n); b.add(i,x); b.sum(l,r);`，ll 单点加/区间和 O(log n)；`RangeBIT b(n); b.add(l,r,x); b.que(l,r);` 区间加/区间和；`inversion_number(a)` 求逆序对 O(n log n)。 / Integer Fenwick trees and inversion counting. |
| [ds/FenwickTree.hpp](ds/FenwickTree.hpp) | `xk::FenwickTree<M> b(n); b.add(i,x); b.sum(l,r);`，泛型（含 modint）加法树状数组；T{} 为零，O(n) 数组构造、O(log n) 操作。 / Generic Fenwick tree. |
| [ds/SparseTable.hpp](ds/SparseTable.hpp) | `SparseTable<ll> st(a); st.query(l,r);`，默认 min；有 Max/Gcd 别名。自定义 `SparseTable<ll,decltype(op)> st(a,op)`，运算须结合且幂等；非空区间，预处理 O(n log n)、查询 O(1)，不可修改。 / Static sparse table. |
| [ds/UnionFind.hpp](ds/UnionFind.hpp) | `UnionFind d(n); d.unite(u,v); d.find(u,v); d.size(u);`，均摊反阿克曼；`PartiallyPersistentUnionFind::unite(t,u,v)` 按递增时间追加，`root(t,u)` 查历史；`UnionFindWithPotential<T>` 维护势差。 / DSU variants. |
| [ds/UnionFindMonoid.hpp](ds/UnionFindMonoid.hpp) | `UnionFindMonoid<T,op,e> d(n); d.merge(u,v); d.get(u);`；连通块聚合，合并顺序不应影响结果时 op 还须交换。 / DSU with component aggregation. |
| [ds/SegmentTree.hpp](ds/SegmentTree.hpp) | `RSQ<ll> st(a); st.set(i,x); st.get(l,r);`；`RmQ<ll>(a,INF)` 最小、`RMQ<ll>(a,-INF)` 最大。另有 `Segtree<T,op>(a,identity)` 的 `prod`、`max_right/min_left`；操作 O(log n)，边界搜索判定须单调且接受单位元。 / Segment trees. |
| [ds/LazySegmentTree.hpp](ds/LazySegmentTree.hpp) | `RAQRSQ<ll> st(a); st.query(l,r,delta); st.get(l,r);`；RAQ=加、RUQ=赋值、RmQ=最小、RSQ=和。赋值懒标记有保留哨兵值，不能用作真实更新。 / Virtual-operation lazy trees. |
| [ds/LSegTree-ATC.hpp](ds/LSegTree-ATC.hpp) | 自有函数指针懒树，文件名保留兼容；`LazySegmentTree<M,N,f,g,h,m1,n1> st(a); st.update(l,r,x); st.query(l,r);`；g 聚合作用，h(old,new) 按先旧后新合成，m1/n1 为单位元。 / Function-pointer lazy tree. |
| [ds/SegmentTreeBeats.hpp](ds/SegmentTreeBeats.hpp) | `SegmentTreeBeats<ll> st(a); st.chmin(l,r,x); st.get_f(l,r); st.get_max(l,r);`，区间取小、和、最大值及单点 set；当前没有区间 chmax/add。值须避开数值极限哨兵，和不能溢出。 / Chmin/sum/max beats. |
| [ds/2DSegmentTree.hpp](ds/2DSegmentTree.hpp) | `SegmentTree2D<T,op,e> st(points)`，points 元素 `{{x,y},value}`；`set(x,y,v)` 只能更新预登记点；`get(x1,x2,y1,y2)` 是**闭矩形**，通常 O(log² n)。op 应为交换幺半群。 / Offline 2D aggregation. |
| [ds/RangeTree.hpp](ds/RangeTree.hpp) | `RangeSet st(points); st.count(x1,x2,y1,y2);`，静态二维点计数，**半开矩形 [x1,x2)×[y1,y2)**，O(log² n)。 / Static 2D point counting. |
| [ds/FastSet.hpp](ds/FastSet.hpp) | `FastSet s(n); s.set(i); s.reset(i); s.next(i); s.prev(i);`，全集 [0,n)，next/prev 为严格后继/前驱，无解 n/-1；查询参数在合法边界内。 / Hierarchical integer set. |
| [ds/SWAG.hpp](ds/SWAG.hpp) | `SWAG<T,decltype(op)> q(op,identity); q.push(x); q.get(); q.pop();`，结合运算滑窗聚合，摊还 O(1)，pop 须非空。 / Sliding-window aggregation. |
| [ds/SET-SizeBalancedTree.hpp](ds/SET-SizeBalancedTree.hpp) | `tatyam::set<int> s; s.insert(x); s.find_by_order(k);`，有序集合及 0-index 第 k 个元素；查找/插入/删除为平衡树操作。 / Ordered set. |

### 自定义 ST 运算 / Custom sparse-table operation

```cpp
#include "templa/ds/SparseTable.hpp"
vector<ll> a{12,18,6,24};
auto op=[](ll x,ll y){return std::gcd(x,y);};
SparseTable<ll,decltype(op)> st(a,op);
auto answer=st.query(1,4); // 6
```

ST 查询两个块会重叠，因此不适用于 sum/XOR。Debug 构建会检查可比较类型的样本幂等律及相邻三元组结合律，但不能证明任意运算合法。
Overlapping blocks require idempotence; sum/XOR are invalid. Debug checks are examples, not proofs.

## 图论 / Graphs

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [graph/GraphTemplate.hpp](graph/GraphTemplate.hpp) | `WeightedGraph g(n); g.add_edge(u,v,w); auto d=Dijkstra(g,s);`；有向用 add_directed_edge，Dijkstra 要求非负边。`UnWeightedGraph` + `BFS`；`WarshallFloyd(g)` O(n³)。 / Basic graphs and shortest paths. |
| [graph/fast_graph.hpp](graph/fast_graph.hpp) | `fast_graph g(n,edges); for(int v:g[u]) ...;`，边为 pair<int,int>，静态无向 CSR；构造 O(n+m)。 / Static CSR graph. |
| [graph/TopologicalSort.hpp](graph/TopologicalSort.hpp) | `auto [order,dag]=xk::topological_sort(g);`，O(n+m)，有环时 dag=false 且 order 可能不完整。 / Kahn topological sort. |
| [graph/SCC.hpp](graph/SCC.hpp) | `xk::SCC g(n); g.add_edge(u,v); g.build();`，O(n+m) 迭代 Kosaraju；`id[v]`、`groups`，跨分量边编号递增，追加后重建。 / Strongly connected components. |
| [graph/TwoSAT.hpp](graph/TwoSAT.hpp) | `xk::TwoSAT s(n); s.add_clause(i,true,j,false); if(s.satisfiable()) auto a=s.answer();`；子句 `(x[i]==true) OR (x[j]==false)`，O(n+子句数)。 / 2-SAT. |
| [graph/LowLink.hpp](graph/LowLink.hpp) | `xk::LowLink g(n); g.add_edge(u,v); g.build();`，无向图割点 articulation、桥 bridge、边双 component、桥森林，O(n+m)。 / Articulation points and bridges. |
| [graph/BiconnectedComponents.hpp](graph/BiconnectedComponents.hpp) | 同上构造/build，增加 blocks、block_edges、block_cut_forest；圆方森林原点 [0,n)，块节点从 n 起。 / Vertex-biconnected blocks. |
| [graph/MST.hpp](graph/MST.hpp) | `xk::kruskal(n, vector<xk::MSTEdge<ll>>)`；边 `{u,v,weight,id}`，返回 weight/edge_ids/components，非连通时是最小生成森林，O(m log m)。 / Minimum spanning forest. |
| [graph/TreeUtils.hpp](graph/TreeUtils.hpp) | `xk::TreeInfo info(g,root); info.parent/depth/subtree_size;` 支持森林、根父亲 -1；`tree_diameter(g)`、`tree_centroids(g)` 要求连通无权树，O(n)。 / Tree information, diameter and centroids. |
| [graph/HLD_EulerTour.hpp](graph/HLD_EulerTour.hpp) | `HLDecomposition h(g,root); h.lca(u,v); h.path_node(u,v,callback);`，callback 接收 [l,r)；还有 subtree_node/path_edge/subtree_edge。连通树，递归预处理，路径聚合顺序不保证适合非交换 op。 / Heavy-light decomposition. |
| [graph/rereootingdp.hpp](graph/rereootingdp.hpp) | `RerootingDP<E,V,merge,e,extend,add_root> dp(n); dp.add_edge(u,v,label); auto ans=dp.reroot();`，连通树，回调实现合并/跨边/加入根，O(n) 次回调。 / Rerooting DP. |
| [graph/Max_Flow-Min_Cost_Max_Flow.hpp](graph/Max_Flow-Min_Cost_Max_Flow.hpp) | `Dinic g(n); g.addedge(u,v,cap); g.maxflow(s,t);`；小规模可用 FF。`MCF g(n); g.addedge(u,v,cap,cost); g.mincostflow(s,t,f);` 返回送满 f 的费用，无法送满返回 -1。容量非负，s!=t；MCF 初始费用非负，调用会修改残量图。 / Flow algorithms. |

### SCC 与 2-SAT / SCC and 2-SAT

```cpp
#include "templa/graph/TwoSAT.hpp"
xk::TwoSAT sat(2);
sat.add_clause(0,true,1,false);
sat.add_clause(0,true,0,true); // force x[0]=true / 强制 x[0] 为真
if(sat.satisfiable()) {
    const auto& values=sat.answer();
    wt(values[0],values[1]);
}
```

## 字符串 / Strings

完整样例、节点字段和 SAM 迁移说明见 [STR/README.md](STR/README.md)。所有字符位置均为 0-index；Trie/AC/SAM/PAM 的字母表是小写 `a..z`，其他接口处理字节而非 Unicode 字符。
See the string guide for full examples and node fields. Automata use lowercase ASCII; other algorithms operate on bytes.

| 头文件 / Header | 入口及用途 / Entry and usage |
|---|---|
| [STR/StringIndex.hpp](STR/StringIndex.hpp) | `xk::str::ROOT/ODD_ROOT/NONE` 统一虚根与缺失编号，自动机自动引入。 / Shared sentinels. |
| [STR/KMP.hpp](STR/KMP.hpp) | `KMP(s)` 前缀函数 O(n)；`kmp_find_all(text,pattern)` 返回所有起点 O(n+m)，空模式匹配 0..n。 / Prefix function and matching. |
| [STR/Zalgorithm.hpp](STR/Zalgorithm.hpp) | `Z(s)`，O(n)，Z[0]=n，空串返回空。 / Z-function. |
| [STR/Manacher.hpp](STR/Manacher.hpp) | `manacher(s)` 奇半径含中心；`manacher_even(s)` 偶半径中心在 i-1/i 之间，O(n)。 / Odd/even palindrome radii. |
| [STR/Trie.hpp](STR/Trie.hpp) | `Trie t; t.insert(s); t.count(s); t.count_prefix(s);`，支持重复及空串；`find` 返回路径节点或 NONE，各 O(串长)。 / Multiset trie. |
| [STR/AhoCorasick.hpp](STR/AhoCorasick.hpp) | `AhoCorasick ac; ac.add_pattern(p); ac.match_counts(text);`，重复/空模式支持，自动 build；`find_all(text,callback)` 输出起点与模式 ID。 / Multi-pattern matching. |
| [STR/PAM.hpp](STR/PAM.hpp) | `PAM p(s); p.occurrences(); p.add('a'); p.build_counts();`，每个普通节点对应不同非空回文；追加后刷新次数，固定字母表 O(n)。 / Eertree. |
| [STR/SAM.hpp](STR/SAM.hpp) | `SAM s(text); s.occurrences(pattern); s.ins(c-'a'); s.build_counts();`，根 -1，pos[i] 表示 text[0..i]；空模式出现 n+1 次，构建 O(n)。 / Suffix automaton. |
| [STR/SuffixArray.hpp](STR/SuffixArray.hpp) | `auto [sa,lcp]=SA(s);`，倍增基数排序 O(n log n) 时间/O(n) 空间，LCP 用 Kasai；sa 不含空后缀，lcp[i] 比较 sa[i]/sa[i+1]。 / Suffix array. |
| [STR/SuffixArrayLCP.hpp](STR/SuffixArrayLCP.hpp) | `SuffixArrayLCP index(s); index.suffix_lcp(i,j); index.substring_lcp(l1,r1,l2,r2); index.compare(...);`，预处理 O(n log n)，查询 O(1)，允许位置 n 表示空后缀。 / Suffix RMQ. |
| [STR/RollingHash.hpp](STR/RollingHash.hpp) | `RollingHash h(s); h.get(l,r); h.LCP(other,l1,r1,l2,r2);`，2^61-1 单模概率哈希；比较时同时检查长度，可能碰撞。 / Rolling hash. |

## 数学、数论、组合 / Mathematics

公式索引见 [math/FORMULAS.md](math/FORMULAS.md)，涵盖组合数、Stirling、Bell、Catalan、Eulerian、分拆、容斥、CRT、数论变换等。
The formula guide covers combinatorics, named sequences, inclusion-exclusion, CRT and arithmetic transforms.

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [math/MillerRabin.hpp](math/MillerRabin.hpp) | `xk::nt::is_prime(n)` / `xk::nt::miller_rabin(n)`：64 位确定性素性判断，负数、0、1 返回 false；支持到 `UINT64_MAX`，O(log n) 次模乘，O(1) 空间。`NumberTheory.hpp` 也会引入。 / Deterministic full-range 64-bit primality test. |
| [math/NumberTheory.hpp](math/NumberTheory.hpp) | `xk::nt::crt(r,m)`、`inv_mod(a,m)`、`pow_mod(a,n,m)`、`floor_sum(n,m,a,b)`；`LinearSieve sieve(N)` 得 primes/spf/phi/mu，`sieve.factorize(x)`。含线性同余、约数/倍数 zeta 及逆变换。 / Number-theory toolkit. |
| [math/ExtGCD.hpp](math/ExtGCD.hpp) | `ll x,y; ll g=extgcd(a,b,x,y);`，ax+by=g，O(log min(a,b))；中间值须适合 ll，超大模逆优先 NumberTheory。 / Extended Euclid. |
| [math/BinaryGCD.hpp](math/BinaryGCD.hpp) | `binary_gcd(u64(a),u64(b))`，Stein 算法，支持零。 / Binary GCD. |
| [math/Combinatorics.hpp](math/Combinatorics.hpp) | `xk::Combinatorics<M> c(N); c.C(n,k); c.P(n,k); c.H(boxes,r); c.catalan(n);`；N! 可逆，O(N) 构建、O(1) 查询。`binomial_any_mod<M>(n,k)` 无逆元，任意正模数，O(n) 筛；Lucas 需小质数整表。 / Combinatorics. |
| [math/CombinatorialSequences.hpp](math/CombinatorialSequences.hpp) | `xk::bell_numbers<M>(n)`、`stirling_first/second<M>(n)`、`derangements/catalan_numbers/eulerian_row/partition_numbers/ordered_bell_numbers`；支持动态与合数模数。Stirling/Bell/Catalan 等多为 O(n²)，错排 O(n)，分拆 O(n√n)。 / Named sequences. |
| [math/BerlekampMassey.hpp](math/BerlekampMassey.hpp) | `auto c=xk::berlekamp_massey(prefix);`，域上 O(n²) 拟合递推，推荐质数 modint。系数 c[j] 乘 a[i-1-j]。 / BM recurrence discovery. |
| [math/LinearRecurrence.hpp](math/LinearRecurrence.hpp) | `xk::linear_recurrence_kth(initial,c,k)`，O(d² log(k+1))；`xk::extrapolate_kth(prefix,k)` 先 BM。k 从 0 开始，外推需真实递推依据。 / Recurrence evaluation. |
| [math/LinearBasis.hpp](math/LinearBasis.hpp) | `LinearBasis<ll,62> b; b.insert(x); b.contain(x); b.qmax(); b.kth(k);`；k 从 0 开始，包含 0；元素非负且位宽合法，基本操作 O(LOG)。 / XOR linear basis. |
| [math/Matrix.hpp](math/Matrix.hpp) | `DynamicMatrix<M> a(n,m); a[i][j]=x; a.pow(k);`；静态为 `StaticMatrix<M,N>`。乘法 O(n³)，求逆需要域，幂要求方阵，负幂要求可逆。 / Static and dynamic matrices. |
| [math/Permutation.hpp](math/Permutation.hpp) | `Permutation p(vector<ll>{1,2,0}); auto q=p.pow(k);`；0-index 双射，支持复合与幂。 / Permutations. |
| [math/SOSDP.hpp](math/SOSDP.hpp) | `subset_zeta(a,n)` / `superset_zeta(a,n)`，数组长 2^n，O(n2^n)；`for_each_nonempty_proper_submask(mask,f)` 不含自身及空集。 / Subset transforms. |
| [math/区间DP.hpp](math/区间DP.hpp) | `interval_dp(n,cost)` O(n³)，`knuth_interval_dp(n,cost)` O(n²)；cost(l,r) 为**闭区间**合并代价，Knuth 要求四边形不等式及决策单调性。 / Interval DP. |

### 模整数与组合数 / Modular arithmetic and combinatorics

```cpp
#include "templa/math/ModInt.hpp"
#include "templa/math/Combinatorics.hpp"
#include "templa/math/CombinatorialSequences.hpp"
using M=xk::DynamicModInt<0>;
M::set_mod(1000000007);
xk::Combinatorics<M> comb(1000);
wt(comb.C(10,3));                 // 120
auto bell=xk::bell_numbers<M>(10); // bell[n] = B_n
M::set_mod(12);                   // old comb/values are now invalid / 旧表失效
wt(xk::binomial_any_mod<M>(10,3)); // 0
```

CRT 无解返回 `{0,0}`，空方程返回 `{0,1}`，合并模数溢出 ll 则抛异常。`floor_sum` 要求 `0<=n<2^32`、`1<=m<2^32`，a/b 可负；ll 结果溢出抛异常，大结果使用 `floor_sum128`。这与旧版模 2^64 回绕行为不同。
CRT checks merged-modulus overflow. Floor sums allow signed coefficients, return checked ll or exact i128, and no longer silently wrap modulo 2^64.

## 几何 / Geometry

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [math/Geometry2D.hpp](math/Geometry2D.hpp) | `xk::geo::IPoint/FPoint`、dot/cross、orientation、Line/Segment、相交/距离/投影；`polar_sort(points,origin)` 从正 x 轴逆时针，同射线近者先，中心点最前，支持 V。整数点与中心绝对值 <=1e18，用 i128；浮点须有限。 / Core 2D geometry. |
| [math/2DPairOperators.hpp](math/2DPairOperators.hpp) | `pair<ll,ll> a,b; auto c=a+b; cross(a,b);`，pair 点运算，乘积仍用原类型，注意溢出；Geometry2D 已自动引入。 / Legacy pair operators. |
| [math/IntegralGeometry.hpp](math/IntegralGeometry.hpp) | 导出全局 `Point=xk::geo::IPoint`、Line、Segment、polar_sort 等；`Point p{1,2};`，兼容旧整数几何入口。 / Integer geometry aliases. |
| [math/ConvexHull.hpp](math/ConvexHull.hpp) | `auto h=xk::geo::convex_hull(points);`，O(n log n)，逆时针、去重、不重复首尾；第二参数 true 保留边界共线点。 / Monotone-chain hull. |
| [math/Polygon.hpp](math/Polygon.hpp) | `polygon_area(p)`、`point_in_polygon(p,q)` O(n)；`point_in_convex_polygon(h,q)` O(log n)，凸包须严格逆时针且无边界冗余点。返回 Location::Outside/Boundary/Inside。 / Polygon area and containment. |
| [math/RotatingCalipers.hpp](math/RotatingCalipers.hpp) | `auto d=xk::geo::convex_diameter(h);`，O(n)，h 为严格逆时针凸包，返回 first/second/squared_distance；空包端点为 -1。 / Convex diameter. |
| [math/DynamicConvexPolygon.hpp](math/DynamicConvexPolygon.hpp) | `Polygon hull; hull.add(x,y); hull.size();`，仅插入，维护 lower/upper map；整数绝对值 <=1e18，总 O(n log n)。 / Insertion-only convex hull. |

```cpp
#include "templa/math/ConvexHull.hpp"
#include "templa/math/RotatingCalipers.hpp"
vector<xk::geo::IPoint> points{{0,0},{2,0},{2,2},{0,2}};
xk::geo::polar_sort(points);
auto hull=xk::geo::convex_hull(points);
auto diameter=xk::geo::convex_diameter(hull);
```

## 卷积与形式幂级数 / Convolution and FPS

| 头文件 / Header | 描述、必要条件及用法 / Description and usage |
|---|---|
| [FPS/Convolution.hpp](FPS/Convolution.hpp) | `xk::convolution(a,b)` 返回模卷积；支持新旧 static/dynamic modint（需 mod/val/pow/inv）；短边 <=32 朴素，否则 NTT 或三模 CRT。模数正 int，CRT 输出长度 <=2^24；`xk::ntt(a,inverse)` 要求质数模数、长度为 2 次幂且整除 mod-1，逆变换自动归一化。 / Generic modular convolution. |
| [FPS/FPS.hpp](FPS/FPS.hpp) | `Poly f(vector<Modint>{1,2,3}); f.inv(n); f.log(n); f.exp(n); f.pow(k,n);`；Poly 默认 998244353；动态用 `xk::FormalPowerSeries<M>`。空及截断规则见下。 / Formal power series. |
| [FPS/FFT.hpp](FPS/FFT.hpp) | 旧固定模数入口：`vector<mm> a,b; auto c=conv(a,b);`，含 modint.hpp。`fft(a)` 正变换，长度正 2 次幂且 <=2^23；优先使用新 Convolution.hpp。 / Legacy NTT. |
| [FPS/FFT_fast.hpp](FPS/FFT_fast.hpp) | 旧优化 NTT，入口同上；额外 `ifft(a)` 是**未归一化**逆变换，需自行除长度，conv 已处理。与 FFT.hpp 二选一。 / Alternative legacy NTT. |

```cpp
#include "templa/FPS/FPS.hpp"
using M=xk::DynamicModInt<7>;
M::set_mod(998244353);
vector<M> a{1,2,3}, b{4,5};
auto c=xk::convolution(a,b); // {4,13,22,15}
xk::FormalPowerSeries<M> f(a);
auto inverse=f.inv(8);       // f*inverse = 1 mod x^8
// exp(log(f)) = f mod x^8, since f[0]=1 / 常数项为 1
auto restored=f.log(8).exp(8);
auto integer_product=xk::convolution_ll(vector<ll>{-1,2},vector<ll>{3,4});
```

- 系数数组第 i 项表示 x^i；`prefix(n)` 截断/补零到 n 项，n=-1 的运算参数使用原长度。 / Coefficients are ascending in degree; prefix pads/truncates.
- `inv` 要求常数项可逆；`log` 要求常数项 1；`exp` 要求常数项 0（空输入按 0）；`pow(k,n)` 要求 k>=0，返回恰好 n 项。 / Respect constant-term preconditions.
- `integral/log/exp` 的所需分母必须可逆，通常选择大于目标次数的质数模数；`pow` 的非零首项也须可逆。普通 convolution 对合数模数可用，不代表所有 FPS 运算都可用。 / Composite-modulus convolution does not imply arbitrary FPS division is valid.
- `/` 是形式级数除法，截断到被除式长度；`div/divmod/%` 是多项式除法，除式最高项必须非零可逆。`D(n)` 导数最多保留 n 项，`integral()` 常数项为零。 / Series division and polynomial division are separate operations.
- `convolution_ll` 要求每个精确结果可由 ll 表示；对于不满足条件的输入，不保证全部溢出都能检测。 / Exact signed convolution requires every result coefficient to fit ll.
- 新实现没有内部蝶形函数依赖；常用 FPS 操作在 NTT 适用时为 O(N log N)，小规模卷积走朴素分支。 / Local Newton iteration and local convolution replace private transform internals.

## 旧接口迁移与互斥项 / Migration and alternatives

| 旧外部功能 / Former external feature | 本项目替代入口 / Local replacement |
|---|---|
| modint / dynamic_modint | `math/ModInt.hpp`：`xk::StaticModInt<M>` / `xk::DynamicModInt<Id>` |
| convolution / convolution_ll | `FPS/Convolution.hpp`：`xk::convolution` / `xk::convolution_ll` |
| suffix_array / lcp_array | `STR/SuffixArray.hpp`：`SA(s)` 一次返回二者；倍增复杂度 O(n log n) |
| crt / inv_mod / pow_mod / floor_sum | `math/NumberTheory.hpp`：`xk::nt`；floor_sum 溢出行为已改为检查 |
| scc / two_sat | `graph/SCC.hpp` / `graph/TwoSAT.hpp`：`xk::SCC` / `xk::TwoSAT` |
| fenwick_tree / dsu | `ds/FenwickTree.hpp` / `ds/UnionFind.hpp` |
| segtree / lazysegtree | `ds/SegmentTree.hpp` / `ds/LSegTree-ATC.hpp`（独立实现，保留旧文件名） |
| maxflow / mincostflow | `graph/Max_Flow-Min_Cost_Max_Flow.hpp`：Dinic / MCF；函数名、返回值不同，按本文使用 |

不保留 `atcoder::` 名称或旧 `aclibrary/...` include 路径；旧题目源码需要改用上表入口，再重新运行 insert.sh。
Old external namespaces/include paths are not retained; update source includes and expand again.

以下旧模板提供重名入口，需要二选一；新 `xk::` 模整数与 FPS 可以共用：
The following legacy headers are alternatives rather than simultaneous includes:

- `static_modint.hpp` 与 `dynamic_modint.hpp`：全局 mint、fac、inv、comb 等重名。
- `modint.hpp` 与 `Comb.hpp`：全局 mm/mod 重名。
- `FPS/FFT.hpp` 与 `FPS/FFT_fast.hpp`：fft/conv/g 重名。
- `ds/LazySegmentTree.hpp` 与 `ds/LSegTree-ATC.hpp`：LazySegmentTree 重名。

## DP 与 BM 专题 / DP and BM guides

BM 的推导、斐波那契跟踪、平方数与固定自动机 DP 示例见 [math/BM_GUIDE.md](math/BM_GUIDE.md)。
新增及已有 DP 的详细状态、复杂度、用法与博客章节映射见 [dp/README.md](dp/README.md)。所有新接口位于 `xk::dp`。

| 文件 / Header | 用途 / Purpose |
|---|---|
| [dp/DPCommon.hpp](dp/DPCommon.hpp) | 不可达表示与溢出检查 / reachability and checked arithmetic |
| [dp/Knapsack.hpp](dp/Knapsack.hpp) | 0/1、完全、多重最优值及部分和/多重计数 / knapsack optima and counts |
| [dp/RollbackKnapsack.hpp](dp/RollbackKnapsack.hpp) | 支持插入删除的 0/1 计数 / dynamic subset-sum counting |
| [dp/SubsequenceDP.hpp](dp/SubsequenceDP.hpp) | LIS、去重子序列、匹配子序列、LCS / subsequence algorithms |
| [dp/DigitDP.hpp](dp/DigitDP.hpp) | 通用有限状态数位 DP / digit DP |
| [dp/IntervalDP.hpp](dp/IntervalDP.hpp) | 双端取数与非负石子合并 / deque game and pile merging |
| [dp/SubsetDP.hpp](dp/SubsetDP.hpp) | 完美匹配、哈密顿路径/回路、子集划分 / subset DP |
| [dp/SOSDP.hpp](dp/SOSDP.hpp) | 子集/超集 zeta 及逆变换 / subset transforms |
| [dp/TreeDP.hpp](dp/TreeDP.hpp) | 独立集、含根连通点集计数和最大权 / tree DP |
| [dp/DAGDP.hpp](dp/DAGDP.hpp) | DAG 路径计数和允许负权的最短路 / DAG DP |
| [dp/InsertionDP.hpp](dp/InsertionDP.hpp) | 相邻不等号排列、连续块插入 DP / insertion DP |
| [dp/AutomatonDP.hpp](dp/AutomatonDP.hpp) | 固定自动机前缀计数与耳 DP / automaton and monotone-stage DP |
| [dp/OptimizationDP.hpp](dp/OptimizationDP.hpp) | 最大权 LIS 与滑窗最小值 DP / transition optimization |

## 验证范围 / Validation scope

`tests/check_standalone.py` 不添加任何第三方 include 路径：逐一编译所有头文件，运行字符串、ST、vec、独立实现与基础结构回归，并展开新实现的综合测试后再编译运行。
The check script compiles every header without third-party include paths, runs regressions, and compiles/runs expanded integration tests.
新算法验证包括：CRT/类欧几里得暴力枚举，NTT/任意模卷积与朴素乘法比较，FPS 逆元及 log/exp/幂恒等式，SCC 可达性、2-SAT 穷举赋值及长链，SA 字节随机串与重复长串。独立编译不等于对每个旧模板所有语义的形式证明。
New algorithms are checked against brute-force references and algebraic identities. Standalone compilation does not prove every legacy algorithm's semantics.

### Miller–Rabin 素性判断 / Primality test

```cpp
#include "templa/math/MillerRabin.hpp"
bool a = xk::nt::is_prime(998244353);                 // true
bool b = xk::nt::miller_rabin(-1LL);                  // false
bool c = xk::nt::is_prime(18446744073709551557ULL);   // true
```

传入至多 64 位的整数；超过 `LLONG_MAX` 的字面量加 `ULL`。使用 `u128` 精确模乘，七组固定底数覆盖全部 `uint64_t`，不是随机测试。只判断是否为素数，不进行质因数分解。仍可用 `insert.sh` 自动展开。

Pass an integer of at most 64 bits; use `ULL` for literals beyond `LLONG_MAX`. Exact `u128` modular multiplication and seven fixed bases cover the full `uint64_t` range deterministically. This tests primality, not factorization; `insert.sh` expands the header as usual.

底数依据 / Base reference: [Jim Sinclair's deterministic witness record](https://miller-rabin.appspot.com/).
