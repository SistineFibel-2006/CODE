# 模板索引

完整独立模板说明及用法见 [ReandME.md](ReandME.md)。所有头文件均不依赖 ACL。
See [ReandME.md](ReandME.md) for the complete standalone guide; no ACL dependency is required.

每个模板头文件都可以从题目文件中通过 `#include "templa/路径/文件.hpp"` 引入；`insert.sh` 会递归展开项目内的模板头文件，保留标准库 `#include`。自定义模板自动引入 `base.hpp`，其标准设定为 C++20。

`rd(...)` / `in(...)` 可递归读取标量、pair、tuple、数组及嵌套容器；`wt(...)` / `out(...)` 可递归输出它们。声明并读入常见变量可以直接写：

```cpp
INT(n, q);          // 读入两个整数
VEC(ll, a, n);      // 读入 n 个 ll
VV(int, grid, n, m);// 读入 n*m 个整数
pll edge; in(edge); // pair 也会递归读取
```

`INT/LL/STR/DBL/LD` 用于标量声明并读入；`VEC/ARR/VV/VVV` 用于容器声明并递归读入。`vec/vv/arr` 只负责声明，不读取输入。

循环宏支持常见写法：`rep(n)`、`rep(i,n)`、`rep(i,l,r)`、`rep(i,l,r,step)`；倒序为 `rrep(n)`、`rrep(i,n)`、`rrep(i,l,r)`。`each(x,range)` 遍历元素，`each(k,v,mp)` 解构 pair。`all(a)`、`all(a,l,r)` 和 `rall(a)` 提供正序/逆序迭代器范围。另有 `sum/dsum/Msum`、`elif`、`pb/em/is`、`fst/snd`、`el`、`dbg`、`as` 和可选的 `YESNO(a,b)` 函数生成宏。

## 常用算法工具

`vec<T>` / `V<T>` 可通过 `v.as_vector()` 或 `static_cast<vector<T>&>(v)` 零拷贝访问底层容器，修改会作用于原数组。
Use as_vector() or a vector-reference cast to borrow the underlying container without copying; mutations affect the original vec.
`static_cast<vector<T>>(v)` 创建副本；`std::move(v).as_vector()` 移出底层容器。
A value cast copies; as_vector() on an rvalue moves the underlying container out.
函数模板推导不会使用转换运算符；需要 `vector` 的模板函数请传 `v.as_vector()`。`polar_sort(v)` 已专门支持 vec/V，可直接原地排序。
Function template deduction does not use conversion operators: pass v.as_vector() to vector-based templates. polar_sort has vec/V overloads for direct in-place sorting.

在需要二分、前缀和、压缩等预处理时加入：

```cpp
#include "templa/common.hpp"

auto [sorted_values, rank] = xk::coordinate_compress(a);
auto prefix = xk::cumsum(a); // prefix[i+1] = sum(a[0..i])
ll boundary = xk::binary_search([](ll x) { return x <= 42; }, 42, 100);
```

`std.cpp` 默认引入 `common.hpp`。这些函数放在 `xk` 命名空间，避免和标准库函数重名。当前包含 `binary_search`、`binary_search_real`、`cumsum`、`sort_unique`、`run_length_encode`、`coordinate_compress`、`count_value`、`count_if_value`、`filter_inplace`、`iota_vector`、`pop`、`floor_div/ceil_div`、`mod_pow`、`factorize`、`divisors` 和 `prime_sieve`。

## 数据结构

| 文件 | 用途 |
|---|---|
| `ds/FenwickTree.hpp` | 泛型树状数组，支持 modint |
| `ds/BIT.hpp` | 单点加、前缀和、区间加区间和、求逆序对 `inversion_number` |
| `ds/SparseTable.hpp` | ST 表：静态区间 min/max/gcd、自定义幂等运算 / static idempotent range queries |
| `ds/UnionFind.hpp` | 普通、可持久化、带势能并查集 |
| `ds/UnionFindMonoid.hpp` | 并查集维护连通块幺半群聚合值 |
| `ds/SegmentTree.hpp` | 通用、RmQ/RMQ/RSQ 和简易最大值线段树 |
| `ds/LazySegmentTree.hpp` | 虚函数式懒惰线段树及常见更新模板 |
| `ds/LSegTree-ATC.hpp` | 独立函数指针懒惰线段树（文件名保留兼容） |
| `ds/SegmentTreeBeats.hpp` | Segment Tree Beats 区间操作 |
| `ds/2DSegmentTree.hpp` | 预先给定点集上的二维聚合线段树 |
| `ds/RangeTree.hpp` | 静态二维矩形点数查询 |
| `ds/FastSet.hpp` | 整数集合的前驱、后继查询 |
| `ds/SWAG.hpp` | 任意结合运算的滑动窗口聚合队列 |
| `ds/SET-SizeBalancedTree.hpp` | `tatyam::set`，支持第 k 个元素和排名 |

### ST 表 / Sparse table

```cpp
#include "templa/ds/SparseTable.hpp"

V<ll> a = {12, 18, 6, 24};
SparseTable<ll> st(a);          // default: minimum / 默认最小值
SparseTableMax<ll> mx(a);       // maximum / 最大值
SparseTableGcd<ll> gcd_st(a);   // nonnegative integers / 非负整数
auto low = st.query(1, 4);      // 6, a[1..3]
auto high = mx.get(0, 2);       // 18, get == query
auto divisor = gcd_st.query(0, 4); // 6

auto bit_or = [](ll x, ll y) { return x | y; };
SparseTable<ll, decltype(bit_or)> custom(a, bit_or);
st.build(V<ll>{9, 3, 7});       // rebuild / 整体重建
```

下标从 0 开始，查询非空区间 `[l,r)`；闭区间 `[l,r]` 用 `query(l,r+1)`。
Indices are zero-based; queries use nonempty half-open intervals. Convert inclusive endpoints by adding one to r.
预处理时间/空间 O(n log n)，查询 O(1)（假设单次运算和复制为 O(1)）；不支持单点修改。
Build time/space is O(n log n), queries are O(1), assuming constant-time operations and copies; point updates are unsupported.
自定义运算须满足结合律和幂等律 `op(x,x)=x`，适用于 min/max/gcd/按位 AND/OR，不能用于 sum/XOR。
Custom operations must be associative and idempotent; min/max/gcd/bitwise AND/OR work, sum/XOR do not.
允许构建空数组，`empty()` 可检查；空区间、反向区间或越界查询抛出 `std::out_of_range`。
Empty arrays may be built and checked with empty(); empty, reversed or out-of-bounds queries throw std::out_of_range.
启用断言且元素类型支持 `==` 时，构建会断言每个输入值及表内聚合值满足 `op(x,x)==x`，并检查相邻输入三元组的结合律；典型的 sum/XOR 误用会触发带原因的断言。
With assertions enabled and equality-comparable elements, construction checks idempotence of inputs/aggregates and associativity on consecutive input triples; typical sum/XOR misuse triggers a descriptive assertion.
这些检查不是数学证明，例如全零输入无法区分 sum 与合法运算；仍需自行保证运算满足条件且无副作用。定义 `NDEBUG` 后移除检查；不支持 `==` 的类型跳过检查。
These checks are not a proof: all-zero inputs cannot expose sum misuse. The operation must still satisfy the laws and be pure. NDEBUG removes checks; types without equality skip them.

## 图论

| 文件 | 用途 |
|---|---|
| `graph/GraphTemplate.hpp` | 加权/无权图、Dijkstra、BFS、Floyd-Warshall |
| `graph/HLD_EulerTour.hpp` | 重轻链分解、LCA、路径和子树区间 |
| `graph/SCC.hpp`, `graph/TwoSAT.hpp` | 强连通分量、2-SAT |
| `graph/fast_graph.hpp` | 静态 CSR 图 |
| `graph/rereootingdp.hpp` | 树上换根 DP |
| `graph/Max_Flow-Min_Cost_Max_Flow.hpp` | Ford-Fulkerson、Dinic、最小费用最大流 |

## 字符串、数学和多项式

| 文件 | 用途 |
|---|---|
| `STR/KMP.hpp`, `STR/Zalgorithm.hpp`, `STR/Manacher.hpp` | 前缀函数、Z 函数、回文半径 |
| `STR/SuffixArray.hpp`, `STR/SuffixArrayLCP.hpp`, `STR/SAM.hpp`, `STR/RollingHash.hpp` | 后缀数组、LCP 查询、后缀自动机、滚动哈希 |
| `STR/Trie.hpp`, `STR/AhoCorasick.hpp`, `STR/PAM.hpp` | 字典树、AC 自动机、回文树 / trie, Aho–Corasick, Eertree |
| `math/ExtGCD.hpp`, `math/BinaryGCD.hpp`, `math/LinearBasis.hpp` | 扩展 gcd、二进制 gcd、XOR 线性基 |
| `math/Matrix.hpp`, `math/Permutation.hpp` | 矩阵运算和排列复合/幂 |
| `math/2DPairOperators.hpp`, `math/Geometry2D.hpp`, `math/IntegralGeometry.hpp` | 2D 点和几何运算 |
| `math/DynamicConvexPolygon.hpp` | 动态插点凸包 |
| `math/SOSDP.hpp`, `math/区间DP.hpp` | 子集/超集 zeta 变换和区间 DP |
| `modint.hpp`, `static_modint.hpp`, `dynamic_modint.hpp`, `Comb.hpp` | 模数类型及组合数 |
| `math/ModInt.hpp`, `FPS/Convolution.hpp` | 轻量模整数、任意 int 模数卷积、整数卷积 |
| `FPS/FFT.hpp`, `FPS/FFT_fast.hpp`, `FPS/FPS.hpp` | NTT、多项式卷积和形式幂级数 |

字符串模板用法见 [STR/README.md](STR/README.md)：位置与普通节点从 0 开始，根为 -1（PAM 辅助根为 -2），缺失节点为 NONE=-3。
See the string guide: zero-based positions/nodes, root -1, PAM auxiliary root -2, missing node NONE=-3.

## 互斥模板

下列头文件提供重名的替代实现，选择其中一个使用：

- `FPS/FFT.hpp` 和 `FPS/FFT_fast.hpp`
- `modint.hpp` 和 `Comb.hpp`（两者都定义 `mm` 与 `mod`）

常用类和函数上方有 Doxygen 注释；在 LSP 中悬停可查看说明、参数约定和区间边界。


### 图论补充 / Additional graph utilities

新增头文件均位于 `graph/`，接口位于 `xk` 命名空间，下标从 0 开始。
All added headers are under `graph/`, use namespace `xk`, and use zero-based indices.

```cpp
#include "templa/graph/BiconnectedComponents.hpp"
xk::BiconnectedComponents graph(n);
graph.add_edge(u, v);  // 返回边编号 / Returns the edge ID.
graph.build();
// graph.bridge[id], graph.articulation[v], graph.component[v]
// graph.blocks, graph.block_edges, graph.block_cut_forest
```

- `LowLink.hpp`：割点、桥、边双分量和桥森林 / articulation points, bridges, bridge components and bridge forest.
- `BiconnectedComponents.hpp`：点双与圆方森林；原顶点 `[0,n)`，块节点从 `n` 开始 / vertex blocks and block-cut forest; block nodes start at `n`.
- `TopologicalSort.hpp`：`auto [order, dag] = xk::topological_sort(g);`，有环时返回部分序列 / returns a partial order when cycles exist.
- `MST.hpp`：`xk::kruskal(n, edges)`，`edges` 类型为 `vector<xk::MSTEdge<ll>>`，结果包含 `weight`、`edge_ids`、`components` / minimum spanning forest with total weight, selected edge IDs and component count.
- `TreeUtils.hpp`：`xk::TreeInfo info(g, root)`，以及 `xk::tree_diameter(g)`、`xk::tree_centroids(g)` / parent, depth, subtree sizes, root paths, diameter path and centroids.

树直径和重心要求输入为连通无权树；`TreeInfo` 也支持森林。
Diameter and centroid helpers require a connected unweighted tree; `TreeInfo` also supports forests.

通过 `insert.sh` 递归展开这些头文件及其依赖。
Use `insert.sh` to recursively expand these headers and their dependencies.

### 线性递推 / Linear recurrences

```cpp
#include "templa/math/LinearRecurrence.hpp"
#include "templa/math/ModInt.hpp"
using Mint = xk::ModInt998244353;
vector<Mint> a{0, 1, 1, 2, 3, 5, 8, 13};
auto c = xk::berlekamp_massey(a);             // {1, 1}
auto answer = xk::linear_recurrence_kth(a, c, 20); // 6765
auto same_answer = xk::extrapolate_kth(a, 20);
```

- `BerlekampMassey.hpp`：BM 求最短递推，O(n²)，要求域上的精确除法，推荐质数模数的 modint。
  BM finds the shortest recurrence fitting the supplied prefix in O(n²), over a field.
- 系数约定：`a[n] = c[0]*a[n-1] + ... + c[d-1]*a[n-d]`；第 k 项从 0 编号。
  Coefficients follow the formula above; indices are zero-based.
- `LinearRecurrence.hpp`：多项式约简求第 k 项，O(d² log(k+1))，额外空间 O(d)。初值至少 d 项，额外提供的项应与递推一致。
  Computes the k-th term by polynomial reduction; provide at least d consistent initial terms.
- 空递推代表恒零序列。BM 仅保证拟合输入；外推必须有题目本身的递推依据。若已知递推阶数至多 d，通常准备至少 2d 项用于恢复。
  An empty recurrence denotes zero. Extrapolation requires the sequence to genuinely satisfy a recurrence; with a known order bound d, supply at least 2d terms.

### 二维几何 / 2D geometry

新接口统一位于 `xk::geo`，整数点为 `IPoint`，浮点点为 `FPoint`。
The new interfaces live in `xk::geo`; use `IPoint` for integer and `FPoint` for floating coordinates.

```cpp
#include "templa/math/Polygon.hpp"
#include "templa/math/RotatingCalipers.hpp"
namespace geo = xk::geo;
vector<geo::IPoint> points{{0,0}, {2,0}, {2,2}, {0,2}, {1,1}};
auto hull = geo::convex_hull(points); // 逆时针、无重复首尾 / CCW, no repeated closing vertex.
auto area = geo::polygon_area(hull);
auto location = geo::point_in_convex_polygon(hull, geo::IPoint{1,1});
// Location::Outside / Boundary / Inside：外部 / 边界 / 内部。
auto diameter = geo::convex_diameter(hull);
auto p = hull[diameter.first], q = hull[diameter.second];
// diameter.squared_distance 是 i128，不要直接用 cout 输出。
// squared_distance uses i128 for integer points; ostream has no built-in i128 output.
```

| 头文件 / Header | 功能 / Features |
|---|---|
| `Geometry2D.hpp` | 点、线、线段、点积叉积、方向、相交、唯一交点、投影、距离 / points, lines, segments, predicates, intersections, projections, distances |
| `ConvexHull.hpp` | 单调链凸包，可选保留边界共线点 / convex hull with optional boundary collinear points |
| `Polygon.hpp` | 面积、简单多边形内点判定 O(n)、严格凸多边形内点判定 O(log n) / areas and point location |
| `RotatingCalipers.hpp` | 严格凸包上的最远点对 O(n) / diameter on a strict convex hull |
| `IntegralGeometry.hpp` | 旧的全局 Point/Line/Segment 整数接口兼容入口 / legacy integer geometry aliases |
| `2DPairOperators.hpp` | 旧 pair 点运算，已移除全局 x/y 宏，可与新几何同时包含 / legacy pair operations without x/y macros |
| `DynamicConvexPolygon.hpp` | 从空集开始的整数动态凸包 / insertion-only integer hull starting empty |

整数几何判定使用 i128，中间量的约定范围为输入坐标绝对值不超过 10^18；多边形面积的累计值也必须可表示。
Integer predicates use i128 for coordinates with absolute value at most 10^18; accumulated polygon areas must also fit.
浮点判定采用绝对 EPS=1e-12，排序使用精确比较；交点、投影和距离返回 long double 近似值。
Floating predicates use absolute EPS=1e-12 and exact sorting; intersections, projections and distances are approximate long double results.
无限直线必须有不同端点；线段允许退化。凸多边形判定和卡壳请传入 `convex_hull(points, false)`，不能保留连续共线中间点。
Infinite lines need distinct endpoints; degenerate segments are supported. Convex point location and calipers expect `convex_hull(points, false)`.
旧代码若依赖 `pair.x/pair.y` 宏，请改为 `.first/.second`，或改用新 `Point<T>` 的 `.x/.y`。
Legacy pair users should replace macro-based `.x/.y` with `.first/.second`, or use the new `Point<T>`.

### 矩阵兼容修复 / Matrix compatibility fixes

`Matrix<T>` 是动态矩阵，`Matrix<T,N,M>` 是定长矩阵；也可用 `DynamicMatrix<T>` 和 `StaticMatrix<T,N,M>`。
Use `Matrix<T>` for dynamic dimensions and `Matrix<T,N,M>` for fixed dimensions; explicit aliases are also available.
逆矩阵要求非奇异方阵；求逆和行列式需要域上的运算，不能直接用整数除法替代。
Inversion requires a nonsingular square matrix; inversion and determinant routines require field arithmetic.

上述头文件均可由 `insert.sh` 递归展开。
All these headers and dependencies can be recursively expanded by `insert.sh`.


### 组合数学与数论 / Combinatorics and number theory

公式与使用条件见 [组合数学与数论公式速查](math/FORMULAS.md)。
See the linked formula handbook for definitions, conditions and usage examples.

- `math/Combinatorics.hpp`：显式 modint 参数的阶乘组合数表、Lucas、任意模数组合数 / factorial tables, Lucas and arbitrary-modulus binomial coefficients.
- `math/CombinatorialSequences.hpp`：两类斯特林数、贝尔数、有序贝尔数、卡特兰数、错排、欧拉数、整数拆分 / Stirling, Bell, ordered Bell, Catalan, derangement, Eulerian and partition numbers.
- `math/NumberTheory.hpp`：线性筛、phi/mu、试除分解、阶乘质因数指数、线性同余、CRT、约数/倍数变换 / sieve, arithmetic functions, factorization, valuations, congruences and divisor transforms.

使用你现有的 `dynamic_modint<id>` 时，先 `set_mod` 再建表。新组合数表无需调用旧 `prepare_factorial()`。
Set the dynamic modulus before constructing values/tables. The new tables do not use the legacy global factorial precomputation.

## DP 与 BM 讲解

- [BM 线性递推详解](math/BM_GUIDE.md)：算法、手算、超大第 k 项与自动机 DP。
- [DP 模板指南](dp/README.md)：按博客系列分类的状态、用法与限制。
