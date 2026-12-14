# 组合数学与数论公式速查 / Combinatorics & Number Theory

约定：下标从 0 开始，`0!=1`，空积为 1，组合计数中的 `0^0=1`。
组合数 `C(n,k)` 在 `n<0`、`k<0` 或 `k>n` 时按 0 处理，除非另行注明。
本页包括已实现接口和仅供查阅的公式；没有接口的项目不代表已实现专用算法。

## 目录

1. [模板入口与动态模数](#模板入口与动态模数)
2. [排列组合与常见恒等式](#排列组合与常见恒等式)
3. [球盒模型与容斥](#球盒模型与容斥)
4. [斯特林数](#斯特林数)
5. [贝尔数与有序贝尔数](#贝尔数与有序贝尔数)
6. [卡特兰数与格路](#卡特兰数与格路)
7. [错排与欧拉数](#错排与欧拉数)
8. [整数拆分](#整数拆分)
9. [生成函数](#生成函数)
10. [群作用与树计数](#群作用与树计数)
11. [整除与质因数](#整除与质因数)
12. [同余与逆元](#同余与逆元)
13. [模组合数](#模组合数)
14. [积性函数与莫比乌斯反演](#积性函数与莫比乌斯反演)
15. [整除分块与类欧几里得](#整除分块与类欧几里得)
16. [常见踩坑与复杂度](#常见踩坑与复杂度)

## 模板入口与动态模数

```cpp
#include "templa/dynamic_modint.hpp"
#include "templa/math/Combinatorics.hpp"
#include "templa/math/CombinatorialSequences.hpp"
#include "templa/math/NumberTheory.hpp"

using M = dynamic_modint<42>; // 与全局 mint 使用不同 id，模数独立
M::set_mod(998244353);       // 必须在创建数值/数组/表之前设置
xk::Combinatorics<M> comb(1000);
auto ways = comb.C(1000, 500);
auto bell = xk::bell_numbers<M>(100);
cout << ways.val() << ' ' << bell[100].val() << '\n';

// 换模数后重建所有模整数数据；旧对象存储的余数不会自动转换。
M::set_mod(12);
auto composite_bell = xk::bell_numbers<M>(20);
auto composite_choose = xk::binomial_any_mod<M>(100, 50);
// comb.C(...) 此时会抛异常，因为 comb 在旧模数下建立。
```

新模板不需要调用旧的 `prepare_factorial()`。表由对象按请求大小分配。
同一 id 的模数是共享状态；不要在一个表的计算过程中切换模数。
你现有 `dynamic_modint` 的 `set_mod(int)` 支持 `1 <= mod <= INT_MAX`。
非默认 id 输出请使用 `.val()`；旧头文件仅为全局 `mint` 定义了流运算符。

| 接口 | 条件 / 用途 |
|---|---|
| `Combinatorics<M>(N)` | `N!` 在当前模数下可逆；质数模 p 时要求 N<p |
| `.C(n,k)` / `.P(n,k)` | 组合数 / 排列数，n 不超过预处理上限 |
| `.H(boxes,r)` | 相同球、不同盒、允许空盒 |
| `.multinomial(groups)` | 多项式系数，分组大小总和不超过上限 |
| `.catalan(n)` | 表覆盖 2n |
| `.lucas(n,k)` | 小质数 p；表必须完整覆盖 0..p-1 |
| `binomial_row<M>(n)` | 杨辉三角单行，无除法，任意模数 |
| `binomial_any_mod<M>(n,k)` | 质因数指数法，无逆元；n 可以大于模数 |
| `stirling_first<M>(n)` | 无符号第一类斯特林数三角表 |
| `stirling_second<M>(n)` | 第二类斯特林数三角表 |
| `bell_numbers<M>(n)` | B[0..n]，集合划分数 |
| `ordered_bell_numbers<M>(n)` | F[0..n]，块有序的集合划分数 |
| `catalan_numbers<M>(n)` | 卡特兰数的无除法版本 |
| `derangements<M>(n)` | 错排数 |
| `eulerian_row<M>(n)` | 第 n 行欧拉数，按下降位置计数 |
| `partition_numbers<M>(n)` | 整数拆分数 |
| `xk::nt::LinearSieve(N)` | `.primes/.spf/.phi/.mu`，`.factorize(x)` |
| `xk::nt::trial_factorize(n)` | 单个正整数试除；不适合超大半素数 |
| `xk::nt::euler_phi(n)` | 通过试除计算 phi(n) |
| `xk::nt::factorial_valuation(n,p)` | 质数 p 在 n! 中的指数 |
| `xk::nt::linear_congruence(a,b,m)` | 解 ax=b (mod m)，返回 {最小非负解, 周期} |
| `xk::nt::crt(r,m)` | 自有广义 CRT，检测模数溢出 |
| `xk::nt::floor_sum(n,m,a,b)` | 自有类欧几里得，检测 ll 溢出 |
| `xk::nt::inv_mod(a,m)` / `pow_mod(a,n,m)` | 扩展欧几里得模逆 / 快速幂 |
| `xk::nt::divisor_zeta/divisor_mobius` | 约数求和变换 / 逆变换 |
| `xk::nt::multiple_zeta/multiple_mobius` | 倍数求和变换 / 逆变换 |

## 排列组合与常见恒等式

$$P(n,k)=\frac{n!}{(n-k)!},\qquad {n\choose k}=\frac{n!}{k!(n-k)!}.$$

多重集合排列（各类数量 $a_1+\cdots+a_r=n$）：
$$\binom{n}{a_1,\ldots,a_r}=\frac{n!}{a_1!\cdots a_r!}.$$

- 对称性：$\binom nk=\binom n{n-k}$。
- Pascal：$\binom nk=\binom{n-1}{k-1}+\binom{n-1}k$。
- 二项式：$(x+y)^n=\sum_{k=0}^n\binom nk x^k y^{n-k}$。
- 行和：$\sum_k\binom nk=2^n$。
- 交错和：$\sum_k(-1)^k\binom nk=0$（$n>0$）。
- 带权：$\sum_k k\binom nk=n2^{n-1}$（$n\ge1$）。
- 二阶：$\sum_k k(k-1)\binom nk=n(n-1)2^{n-2}$（$n\ge2$）。
- 平方：$\sum_k\binom nk^2=\binom{2n}n$。
- 曲棍球棒：$\sum_{i=r}^{n}\binom ir=\binom{n+1}{r+1}$。
- Vandermonde：$\sum_k\binom ak\binom b{r-k}=\binom{a+b}r$。
- 吸收：$k\binom nk=n\binom{n-1}{k-1}$。
- 圆排列：n 个不同元素只将旋转视为相同，方案数 $(n-1)!$（$n\ge1$）；若还把翻转视为相同，需重新考虑对称性。

## 球盒模型与容斥

n 个球放进 k 个盒子，`S(n,k)` 是第二类斯特林数：

| 球 | 盒 | 允许空盒 | 不允许空盒 |
|---|---|---|---|
| 不同 | 不同 | $k^n$ | $k!S(n,k)$ |
| 不同 | 相同 | $\sum_{j=0}^k S(n,j)$ | $S(n,k)$ |
| 相同 | 不同 | $\binom{n+k-1}{k-1}$ | $\binom{n-1}{k-1}$ |
| 相同 | 相同 | n 拆成至多 k 个正整数 | n 拆成恰好 k 个正整数 |

后两行的组合数表达式通常要求 $k\ge1$；$k=0$ 时仅 $n=0$ 有一个空方案。

隔板法：$x_1+\cdots+x_k=n$。
- $x_i\ge0$：$\binom{n+k-1}{k-1}$。
- $x_i\ge l_i$：先令 $y_i=x_i-l_i$。
- $0\le x_i\le U$：
$$\sum_{j=0}^{k}(-1)^j\binom kj\binom{n-j(U+1)+k-1}{k-1}.$$
- 上界分别为 $U_i$：对选中的集合 J 减去 $\sum_{i\in J}(U_i+1)$ 后容斥。

容斥原理：
$$\left|\bigcup_{i=1}^k A_i\right|=\sum_{\emptyset\ne J\subseteq[k]}(-1)^{|J|+1}\left|\bigcap_{j\in J}A_j\right|.$$
满射计数：$\sum_{j=0}^k(-1)^j\binom kj(k-j)^n=k!S(n,k)$。

## 斯特林数

**无符号第一类** $c(n,k)$：n 个元素的排列中恰有 k 个循环的方案数。
$$c(n,k)=c(n-1,k-1)+(n-1)c(n-1,k).$$
**第二类** $S(n,k)$：n 个不同元素分成 k 个非空无序集合。
$$S(n,k)=S(n-1,k-1)+kS(n-1,k).$$
边界均为 `(0,0)=1`，n>0 时 `(n,0)=0`，越界为零。

有符号第一类为 $s(n,k)=(-1)^{n-k}c(n,k)$，与本模板返回的无符号版本不同。
$$x^{\underline n}=\sum_k s(n,k)x^k,\qquad x^n=\sum_k S(n,k)x^{\underline k}.$$
$$S(n,k)=\frac1{k!}\sum_{j=0}^k(-1)^{k-j}\binom kj j^n.$$
最后一个公式在模意义下使用除法时要求 k! 可逆；递推版没有这个限制。
EGF：$\sum_{n\ge0}S(n,k)x^n/n!=(e^x-1)^k/k!$。
定义和符号可核对 [NIST DLMF §26.8](https://dlmf.nist.gov/26.8)。

## 贝尔数与有序贝尔数

贝尔数 B(n)：n 个不同元素划分为任意多个非空无序集合。
$$B(0)=1,\quad B(n)=\sum_{k=0}^n S(n,k),\quad B(n+1)=\sum_{k=0}^n\binom nk B(k).$$
前几项（n=0 起）：`1, 1, 2, 5, 15, 52, 203, 877, 4140, 21147`。
EGF：$\sum_{n\ge0}B(n)x^n/n!=\exp(e^x-1)$。

贝尔三角：`a[0][0]=1`，`a[n][0]=a[n-1][n-1]`，
`a[n][k]=a[n][k-1]+a[n-1][k-1]`，则 `B(n)=a[n][0]`。
本模板采用该递推，适用于任意模数。定义与生成函数参见 [NIST DLMF §26.7](https://dlmf.nist.gov/26.7)。

有序贝尔数 / Fubini 数：块之间有顺序，块内无顺序。
$$F(n)=\sum_{k=0}^n k!S(n,k),\qquad \sum_{n\ge0}F(n)\frac{x^n}{n!}=\frac1{2-e^x}.$$
前几项：`1, 1, 3, 13, 75, 541, 4683`。
不要将 n 个元素的集合划分 B(n) 与整数 n 的拆分 p(n) 混淆。

## 卡特兰数与格路

$$C_n=\frac1{n+1}\binom{2n}n=\binom{2n}n-\binom{2n}{n+1}.$$
$$C_0=1,\qquad C_n=\sum_{i=0}^{n-1}C_iC_{n-1-i}.$$
前几项：`1, 1, 2, 5, 14, 42, 132, 429`。
应用：n 对合法括号、n 个内部节点的有序满二叉树、凸 (n+2) 边形的三角剖分、Dyck 路径。
差分组合数公式不用除 n+1，但计算组合数本身仍需选择适合模数的方法。
公式可核对 [NIST DLMF §26.5](https://dlmf.nist.gov/26.5)。

格路从 (0,0) 到 (a,b)，每次向右或向上一步：$\binom{a+b}a$。
当 a>=b 时，始终满足 y<=x 的路径数：
$$\binom{a+b}b-\binom{a+b}{b-1}.$$
Fuss–Catalan（m>=1）：$\frac1{mn+1}\binom{(m+1)n}n$；模运算时注意分母可逆条件。

## 错排与欧拉数

错排 D(n)：n 个元素均不在原位。
$$D_0=1,\ D_1=0,\ D_n=(n-1)(D_{n-1}+D_{n-2}).$$
等价形式：$D_n=nD_{n-1}+(-1)^n=n!\sum_{j=0}^n(-1)^j/j!$。
恰好 k 个固定点：$\binom nkD_{n-k}$。
前几项：`1, 0, 1, 2, 9, 44, 265, 1854`。

欧拉数 A(n,k)：n 个元素的排列恰有 k 个下降位置（相邻位置 i 满足 p[i]>p[i+1]）。
$$A(n,k)=(k+1)A(n-1,k)+(n-k)A(n-1,k-1).$$
$A(0,0)=1$；n>0 时 $0\le k<n$；行和为 n!。
n=4 行：`1, 11, 11, 1`（模板多返回末尾一个 0）。
欧拉数 A(n,k) 与数论欧拉函数 phi(n) 完全是不同对象。

## 整数拆分

p(n)：将整数 n 写成若干正整数之和，不计顺序，p(0)=1。
$$\sum_{n\ge0}p(n)x^n=\prod_{j\ge1}\frac1{1-x^j}.$$
Euler 五边形递推：
$$p(n)=\sum_{k\ge1}(-1)^{k-1}\left[p\left(n-\frac{k(3k-1)}2\right)+p\left(n-\frac{k(3k+1)}2\right)\right],$$
其中 p(负数)=0。前几项：`1,1,2,3,5,7,11,15,22,30,42`。

- 部分大小至多 k ↔ 部分个数至多 k（共轭分拆）。
- 恰好 k 个正整数：每部分减 1，转为 n-k 的至多 k 部分拆分。
- 各部分互不相同：生成函数 $\prod_{j\ge1}(1+x^j)$。
- 仅允许奇数部分：$\prod_{j\ge1}(1-x^{2j-1})^{-1}$；与互不相同部分的拆分数相等。
- 有限允许集合 W：完全背包，外层枚举 w，内层升序枚举总和；内层降序则每种大小最多用一次。

## 生成函数

OGF：$A(x)=\sum a_nx^n$；EGF：$A(x)=\sum a_nx^n/n!$。

| 操作 | 系数关系 |
|---|---|
| OGF 乘积 | $c_n=\sum_{k=0}^n a_kb_{n-k}$ |
| EGF 乘积 | $c_n=\sum_{k=0}^n\binom nk a_kb_{n-k}$ |
| OGF 前缀和 | $A(x)/(1-x)$ |
| OGF 下标加权 | $xA'(x)$ 的系数为 $na_n$ |
| 可选一个权重 w 的物品 | $1+x^w$ |
| 可无限选权重 w 的物品 | $1/(1-x^w)$ |
| 有序序列构造 | $1/(1-A(x))$，要求 A(0)=0 |
| 带标号集合构造（EGF） | $\exp(A(x))$，要求 A(0)=0 |

模数下使用 EGF、积分、log、exp 时，相关整数分母必须可逆。
已有 FPS 模板绑定 998244353，不能因为本批组合模板支持 dynamic_modint 就默认 FPS 也支持任意模数。

## 群作用与树计数

Burnside 引理：有限群 G 作用在有限对象集合上，轨道数
$$\frac1{|G|}\sum_{g\in G}|\operatorname{Fix}(g)|.$$
q 种颜色、长度 n 的项链，只将旋转视为相同（n>=1）：
$$\frac1n\sum_{d\mid n}\varphi(d)q^{n/d}.$$
翻转也相同的手镯需使用二面体群，不能直接套项链公式。
若模数与 |G| 不互质，不能直接求 |G| 的模逆；可在适当扩大的整数模数下计算可整除的分子再做整数除法。

Cayley：n>=2 个带标号顶点的无根树有 $n^{n-2}$ 棵；n=1 时为 1。
给定度数 $d_i\ge1$、$\sum d_i=2n-2$：
$$\frac{(n-2)!}{\prod_i(d_i-1)!}.$$
矩阵树定理：无向图拉普拉斯矩阵删除同一行列后的行列式等于生成树数；带权版本计数边权乘积之和。
模意义高斯消元要求所用主元可逆；任意合数模数不能直接套域上的消元。

## 整除与质因数

设 $n=\prod p_i^{a_i}>0$。

| 量 | 公式 |
|---|---|
| 约数个数 tau(n) | $\prod_i(a_i+1)$ |
| 约数和 sigma(n) | $\prod_i(1+p_i+\cdots+p_i^{a_i})$ |
| 欧拉函数 phi(n) | $n\prod_{p\mid n}(1-1/p)$ |
| 莫比乌斯 mu(n) | 含平方因子为 0，否则 $(-1)^{\text{不同质因数个数}}$ |
| gcd | 每个质因子的指数取 min |
| lcm | 每个质因子的指数取 max |

$\gcd(a,b)\operatorname{lcm}(a,b)=ab$（正整数）；实现优先 `a/gcd(a,b)*b`，仍需检查乘法溢出。
约数和的几何级数分式 $(p^{a+1}-1)/(p-1)$ 在模意义下要求 p-1 可逆；否则直接求和或用无除法的倍增。
Legendre：$v_p(n!)=\sum_{j\ge1}\lfloor n/p^j\rfloor$，p 必须为质数。
Kummer：质数 p 在 C(n,k) 中的指数等于 k 与 n-k 在 p 进制相加时的进位次数。

## 同余与逆元

模逆存在当且仅当 $\gcd(a,m)=1$。
- 扩展欧几里得：$ax+my=\gcd(a,m)$；互质时 x 是 a 的模逆。
- Fermat：质数 p 且 p 不整除 a 时 $a^{p-1}\equiv1\pmod p$，逆元为 $a^{p-2}$。
- Euler：互质时 $a^{\varphi(m)}\equiv1\pmod m$。
- 底数不互质时，不可直接把指数对 phi(m) 取模。

线性同余 $ax\equiv b\pmod m$，d=gcd(a,m)。
若 d 不整除 b 无解；否则约去 d 后求逆，解的周期为 m/d，在模 m 下有 d 个不同解。

广义 CRT 合并：$x\equiv a\pmod m$，$x\equiv b\pmod n$。
要求 $b-a$ 能被 gcd(m,n) 整除；合并后周期为 lcm(m,n)。不要求模数两两互质。
本模板独立实现：无解返回 `{0,0}`，空方程组返回 `{0,1}`，模数须为正；lcm 超出 ll 时抛出 overflow_error。
实现及约定见 `NumberTheory.hpp`。

## 模组合数

1. **质数模 p、n<p、多次查询**：阶乘与逆阶乘表，O(N) 预处理、O(1) 查询。
2. **小质数模 p、n 很大**：Lucas：
   $$\binom nk\equiv\prod_i\binom{n_i}{k_i}\pmod p,$$
   其中 n_i、k_i 是 p 进制各位；某位 k_i>n_i 时结果为零。
3. **合数模数、中等 n、少量查询**：本模板 `binomial_any_mod`，分解 n!、k!、(n-k)! 的质因数指数后相乘，无除法。
4. **任意模数、小 n、整行结果**：Pascal 递推 `binomial_row`。
5. **大 n、合数模数**：通常需对各质数幂计算去除 p 因子的阶乘，再 CRT；本批未实现专用的质数幂组合数算法。

不能把 `n!/(k!(n-k)!)` 直接照搬为非可逆元素的模除法。
合数模数不意味着任何阶乘表都不能用：准确条件是预处理最大阶乘 N! 与模数互质。

## 积性函数与莫比乌斯反演

积性：gcd(a,b)=1 时 f(ab)=f(a)f(b)。phi、mu、tau、sigma 均积性，但一般不是完全积性。
Dirichlet 卷积：$(f*g)(n)=\sum_{d\mid n}f(d)g(n/d)$。
令 `1(n)=1`，`id(n)=n`，epsilon(1)=1、其余为 0：
$$\mu*1=\varepsilon,\quad \varphi*1=id,\quad 1*1=\tau,\quad id*1=\sigma.$$

约数形式：
$$F(n)=\sum_{d\mid n}f(d)\iff f(n)=\sum_{d\mid n}\mu(d)F(n/d).$$
有限倍数形式：
$$F(d)=\sum_{d\mid k,\ k\le N}f(k)\iff f(d)=\sum_{j\le N/d}\mu(j)F(dj).$$
模板变换输入为长度 N+1 的 vector，下标 0 不参与，结果保持该项不变。
所有变换只用加减法，支持任意模数的 dynamic_modint。

互质有序数对：
$$\#\{1\le a\le N,1\le b\le M:\gcd(a,b)=1\}=\sum_{d=1}^{\min(N,M)}\mu(d)\lfloor N/d\rfloor\lfloor M/d\rfloor.$$
GCD 求和：
$$\sum_{a=1}^{N}\sum_{b=1}^{M}\gcd(a,b)=\sum_{d=1}^{\min(N,M)}\varphi(d)\lfloor N/d\rfloor\lfloor M/d\rfloor.$$

## 整除分块与类欧几里得

对 $\lfloor N/i\rfloor$ 相同的区间 `[l,r]`：
```cpp
for (long long l=1; l<=N; ) {
    long long quotient=N/l;
    long long r=N/quotient;
    // [l,r] 上商相同 / same quotient on [l,r]
    if(r==N) break; // 避免 N=LLONG_MAX 时 r+1 溢出
    l=r+1;
}
```
区间数量 O(sqrt(N))；结合 mu/phi 的前缀和可加速上一节的求和。
两种商同时恒定时，右端点取 `min(N/(N/l), M/(M/l))`，遍历至 min(N,M)。

`xk::nt::floor_sum(n,m,a,b)` 计算
$$\sum_{i=0}^{n-1}\left\lfloor\frac{ai+b}{m}\right\rfloor.$$
要求 `0<=n<2^32`、`1<=m<2^32`，a/b 为有符号 ll；`floor_sum` 超出 ll 时抛出 overflow_error，`floor_sum128` 返回精确 i128 结果，不回绕。

## 常见踩坑与复杂度

| 模板 | 时间 | 额外空间 | 支持合数模数 |
|---|---|---|---|
| 阶乘组合数表 | O(N) 建表 | O(N) | 仅 N! 可逆时 |
| Pascal 单行 | O(n²) | O(n) | 是 |
| 质因数指数组合数 | O(n) 线性筛，外加各质数幂计算 | O(n) | 是 |
| 斯特林数三角表 | O(n²) | O(n²) | 是 |
| 贝尔数 / 有序贝尔数 | O(n²) | O(n) | 是 |
| 卡特兰数递推 | O(n²) | O(n) | 是 |
| 错排 | O(n) | O(n) | 是 |
| 欧拉数单行 | O(n²) | O(n) | 是 |
| 整数拆分 | O(n sqrt(n)) | O(n) | 是 |
| 线性筛 | O(N) | O(N) | 整数计算 |
| 约数/倍数变换及逆变换 | O(N log N) | O(N) | 是 |

- 不要把 O(n²) 的贝尔数/斯特林数模板用于 n=10^5；大规模需要更快的多项式算法。
- `dynamic_modint` 支持合数模数的加减乘，但除法仍然要求分母可逆。
- 本批使用显式模板参数 M，不改变旧 `Comb.hpp` 固定 998244353 的行为。
- 使用新接口时无需旧的全局 fac/inv 表；旧 dynamic_modint 头文件仍声明了这些数组。
- 所有新增模板都是 `.hpp`，有中英双语接口说明，可以由 `insert.sh` 递归展开。
