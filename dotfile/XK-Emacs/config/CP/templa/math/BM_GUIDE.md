# BM 线性递推：从序列到第 k 项 / Berlekamp–Massey guide

BM（Berlekamp–Massey）解决的是：给定一个序列前缀，在一个域上找到能解释该前缀的最短线性递推。它不凭空证明数列未来规律，也不单独负责计算超大的第 k 项。
BM finds a shortest recurrence fitting a finite prefix over a field. Future extrapolation needs a genuine recurrence assumption; fast term evaluation is a separate algorithm.

本项目入口：

- [BerlekampMassey.hpp](BerlekampMassey.hpp)：`xk::berlekamp_massey(prefix)` 找系数。
- [LinearRecurrence.hpp](LinearRecurrence.hpp)：`xk::linear_recurrence_kth(initial,c,k)` 求第 k 项。
- `xk::extrapolate_kth(prefix,k)`：把上述两步接起来。
- [../dp/AutomatonDP.hpp](../dp/AutomatonDP.hpp)：生成固定状态转移 DP 的前缀，可作为 BM 输入。

## 1. 什么是线性递推？ / Linear recurrences

阶数 d 的齐次常系数线性递推写成

\[
a_n=c_0a_{n-1}+c_1a_{n-2}+\cdots+c_{d-1}a_{n-d},\quad n\ge d.
\]

“线性”表示旧项只乘系数后求和；“常系数”表示 c 不随 n 变化；“齐次”表示没有额外独立项。前 d 项是初值。数组下标和 k 都从 0 开始。
Coefficients are constant in n, and the first d values are initial conditions. All indices are zero-based.

例子：

| 序列 / Sequence | 递推 / Recurrence | 返回系数 / Returned c |
|---|---|---|
| 0,1,1,2,3,5,8,... | a[n]=a[n-1]+a[n-2] | `{1,1}` |
| 1,2,4,8,16,... | a[n]=2a[n-1] | `{2}` |
| 0,1,4,9,16,25,... | a[n]=3a[n-1]-3a[n-2]+a[n-3] | `{3,-3,1}`，在模 p 下 -3 输出 p-3 |
| 全零 / all zeros | 恒零 / zero | `{}` |

平方数的三阶关系来自三阶差分为 0。阶数会随所处域而变化，例如特殊小模数可能让序列退化成更低阶。
The square sequence has zero third differences. Minimal order may change after reducing modulo a prime.

`a[n]=a[n-1]+1` 虽有常数项，仍可以相邻两式相减变成 `a[n]=2a[n-1]-a[n-2]`。也可以在状态里加入恒定的 1。并非所有非齐次式都能不加条件地这样处理。
Some affine transitions become homogeneous after augmenting the state by a constant 1.

## 2. BM 与解线性方程有什么区别？ / Why BM?

如果已知 d，用多个方程求 c 本来可以做高斯消元。但 d 未知时还要找最小阶数，且朴素消元代价较高。BM 按顺序读入项，维护当前能解释已处理前缀的最短关系；出现失配时做一次有依据的修正。
BM incrementally maintains a shortest model, updating it only when a new term disagrees.

对 N 项，当前实现最坏 O(N²) 时间、O(N) 空间，常写作约 O(Nd)。若真实阶数上界是 D，且递推从相应初值后就成立，在精确域运算下准备前 **2D 项** 足以恢复一个可用于后续的递推。已有题目初值不足时不能硬外推。
With a proven order bound D and a valid recurrence from its initial conditions, 2D exact field-valued terms suffice. A short prefix alone is not a proof.

实战建议：用 2D 项拟合，再用额外若干项验证；验证只能增加可信度，不能替代阶数与递推存在性的证明。
A held-out suffix is useful for catching mistakes, but is not a proof of future behavior.

## 3. 差异量 delta 与连接多项式 / Discrepancy

对斐波那契，预测值是 `a[i-1]+a[i-2]`，差异量就是

\[
\delta_i=a_i-(a_{i-1}+a_{i-2}).
\]

代码内部存储的是带相反符号的连接多项式：

\[
C(x)=1+C_1x+\cdots+C_Lx^L,
\qquad a_i+\sum_{j=1}^LC_ja_{i-j}=0.
\]

因此内部 `C={1,-1,-1}` 才对应外部返回的 `{1,1}`。内部计算

\[
\delta_i=a_i+\sum_{j=1}^LC_ja_{i-j}.
\]

- delta=0：现有模型预测正确，继续读下一项。
- delta!=0：需要修正，但不能只强行改一个系数，因为那可能破坏之前已经成立的关系。

The implementation stores a connection polynomial with the opposite sign convention to the public recurrence vector.

## 4. 如何修正？ / Repairing the model

模板变量含义：

| 变量 | 含义 / Meaning |
|---|---|
| `c` | 当前连接多项式 C / current connection polynomial |
| `length` | 当前最短阶数 L / current order |
| `b` | 上一次阶数增加时，修正前保存的连接多项式 B / saved previous model |
| `last` | 那次失配的非零差异量 / saved nonzero discrepancy |
| `shift` | 当前与保存的那次失配相距多少位置 / shift since that failure |

修正公式：

\[
C(x)\leftarrow C(x)-\frac{\delta}{\mathrm{last}}x^{\mathrm{shift}}B(x).
\]

直觉：B 在过去某个位置产生了已知误差 last；平移它，让这个“已知误差”对准当前项，再乘 delta/last，就能抵消当前误差。保存 B 和更新时间的规则保证这次修正不会破坏已经需要成立的前缀关系。
Shift the saved model until its known discrepancy aligns with the new one, then scale it to cancel that discrepancy.

代码对应：

```cpp
auto previous = c;
T scale = delta / last;
if(c.size() < b.size() + shift)
    c.resize(b.size() + shift, T(0));
for(int j=0; j<(int)b.size(); ++j)
    c[j+shift] -= scale*b[j];
```

出现非零差异时，BM 的核心最短阶数性质给出：新阶数为

\[
L' = \max(L, i+1-L).
\]

若 `2*L<=i`，则必须增阶到 `i+1-L`，并保存修正前的 c、当前 delta，重置 shift=1；否则保持 L，只增加 shift。这个最短阶数性质是 BM 正确性的关键，不能把“发现失配就 L++”当作等价算法。
On failure the new shortest order is max(L,i+1-L); simply incrementing L is not equivalent.

## 5. 手算斐波那契 / Fibonacci trace

输入 `0,1,1,2,3,5,8,13`。初始化 `C=B={1}`，`L=0`，`last=1`，`shift=1`。表中 C 是**处理完该项后**的内部系数。

| i | a[i] | 修正前 delta | L：旧→新 | 处理后的 C |
|---:|---:|---:|---|---|
| 0 | 0 | 0 | 0→0 | `{1}` |
| 1 | 1 | 1 | 0→2 | `{1,0,-1}` |
| 2 | 1 | 1 | 2→2 | `{1,-1,-1}` |
| 3 | 2 | 0 | 2→2 | `{1,-1,-1}` |
| 4 | 3 | 0 | 2→2 | `{1,-1,-1}` |
| 5 | 5 | 0 | 2→2 | `{1,-1,-1}` |

为什么读到 `[0,1]` 就需要二阶？一阶式 `a[1]=c*a[0]` 无论 c 是什么都只能得到 0，而真实值是 1。二阶时这两项都作为初值，暂时还没有必须检验的递推等式。
A first-order homogeneous recurrence cannot produce 1 from a previous value of 0, so two initial terms are needed.

读入 a[2]=1 时，临时模型 `a[n]=a[n-2]` 预测 0，于是再修正，得到 `a[n]=a[n-1]+a[n-2]`。最后去掉 C 的首项 1，再取相反数，返回 `{1,1}`。
The next discrepancy repairs the temporary model into the Fibonacci recurrence.

## 6. 如何从递推求超大第 k 项？ / Polynomial reduction

BM 只找 c。按递推逐项求 a[k] 仍要 O(kd)，所以本项目另用多项式约简快速幂。

对应特征多项式：

\[
P(x)=x^d-c_0x^{d-1}-c_1x^{d-2}-\cdots-c_{d-1}.
\]

在模 P 的多项式环里，有 `x^d = c[0]x^(d-1)+...+c[d-1]`。如果

\[
x^k\bmod P(x)=r_0+r_1x+\cdots+r_{d-1}x^{d-1},
\]

那么

\[
a_k=r_0a_0+r_1a_1+\cdots+r_{d-1}a_{d-1}.
\]

可以把 `x^j` 理解为“向前移动 j 项”的算子；递推正好说明 P 对序列的作用为零。
Think of x as a shift operator: the recurrence says that P annihilates the sequence.

斐波那契中 P=x²-x-1，因此：

- x² ≡ x+1
- x³ ≡ 2x+1
- x⁴ ≡ 3x+2
- x⁵ ≡ 5x+3

所以 F[5]=3F[0]+5F[1]=5。

模板用二进制快速幂计算 x^k mod P；一次乘法和约简 O(d²)，总计 **O(d² log(k+1))**，额外空间 O(d)。这一阶段只用加乘，不用除法；已知正确递推时可以用于合数模数，但 BM 恢复阶段不能因此省略域的条件。
Term evaluation needs only addition and multiplication; recurrence discovery needs field division.

## 7. 可直接运行的例子 / Runnable example

```cpp
#include "templa/math/ModInt.hpp"
#include "templa/math/LinearRecurrence.hpp"

signed main() {
    using M=xk::ModInt998244353;
    vector<M> a{0,1,1,2,3,5,8,13};
    auto c=xk::berlekamp_massey(a); // {1,1}
    wt(c);
    wt(xk::linear_recurrence_kth(a,c,20)); // 6765
    wt(xk::extrapolate_kth(a,20));          // 6765
    wt(xk::linear_recurrence_kth(a,c,1000000000000000000ULL));
}
```

若递推本来已知，就直接传入 c，不必先跑 BM。k 是第 k 项，下标从 0 开始；初值至少 d 项，额外传入的项也应与递推一致。
If coefficients are known, skip BM. Initial values must be consistent with the recurrence.

## 8. DP 为什么能接 BM？ / Fixed-state DP to BM

例子：长度 n 的二进制串，不允许连续两个 1，求数量 a[n]。状态定义为末尾是 0 / 1；长度 0 时把空串放在“允许继续加 1”的状态 0。

\[
f_{n+1,0}=f_{n,0}+f_{n,1},\quad
f_{n+1,1}=f_{n,0},\quad
(f_{0,0},f_{0,1})=(1,0).
\]

总数前缀是 `1,2,3,5,8,13,...`，BM 找到 `{1,1}`。完整示例：

```cpp
#include "templa/math/ModInt.hpp"
#include "templa/math/LinearRecurrence.hpp"
#include "templa/dp/AutomatonDP.hpp"

signed main() {
    using M=xk::ModInt998244353;
    vector<vector<pair<int,M>>> edges={
        {{0,1},{1,1}}, // state 0: append 0 or 1 / 状态 0 可接 0 或 1
        {{0,1}}        // state 1: append 0 only / 状态 1 只能接 0
    };
    auto prefix=xk::dp::automaton_count_prefix<M>(edges,{1,0},{true,true},8);
    auto c=xk::berlekamp_massey(prefix);
    wt(xk::linear_recurrence_kth(prefix,c,10)); // 144
}
```

这不是因为“所有 DP 都能 BM”，而是这里有**固定的线性转移矩阵**：`v[n+1]=T*v[n]`。若状态数为 S，Cayley–Hamilton 定理说明 T 满足一个次数 S 的多项式，于是任何固定线性观测 `a[n]=w^T*v[n]` 都满足阶数至多 S 的线性递推。
A fixed S-state linear transition implies an order-at-most-S recurrence for every fixed linear observation, by Cayley–Hamilton.

适用：固定图上长度为 n 的游走数、固定自动机接受长度为 n 的字符串数、固定宽度轮廓转移的计数等。
Useful examples include walk counts and fixed automaton/profile transitions.

不能直接套：状态数随 n 无界增长、转移每步任意变化、取 min/max 的最优化 DP、没有递推依据的猜数列。周期转移可以考虑合并一个周期，但不同余数类需要处理好初值。
Growing states, arbitrary time-varying transitions and min/max DPs do not automatically qualify.

## 9. 使用前检查 / Checklist

1. **代数结构**：BM 推荐质数模数的 modint；动态模数也可以，但先 set_mod(质数)，全程不变。普通整数除法会截断；浮点误差会破坏 delta==0；合数模数的非零元素不一定可逆。
2. **样本量**：有真实阶数上界 D 时，至少取 2D 项；不要把“样本拟合成功”当成证明。
3. **起始位置**：如果递推只在较晚位置成立，先去掉暂态前缀，再在尾部恢复并调整查询下标。
4. **模意义**：恢复的是该模数下的递推，负系数显示为模数减去其绝对值是正常的。
5. **边界**：空/全零输入返回空递推，模板将其视为恒零；有限全零前缀也可能之后才出现非零项，需要题目条件排除。
6. **复杂度**：若 D 很大，O(D² log k) 仍可能太慢；当前模板没有自动切换到 Bostan–Mori。

以上是对项目中实现的解释；相关 DP 分类与新增模板用法见 [../dp/README.md](../dp/README.md)。
