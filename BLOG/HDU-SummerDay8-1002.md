# HDU-SummerDay8-1002 会自动求和的序列

[1002 会自动求和的序列](https://acm.hdu.edu.cn/contest/problem?cid=1236&pid=1002)

> [!note]
>
> 长度为 $n$ 的序列 $a, b$
>
> 有 $m$ 次操作，每次操作之前，对于每一个 $i \in [1, n]$，必定执行 $a_i := a_i + b_i$，然后执行下列两种操作之一：
>
> - `1 l r x`：对于所有 $i \in[l, r]$，执行 $b_i := b_i + x$
> - `2 l r`：求区间和 $\sum_{i=l}^r a_i$
>
> **「约束」**：
>
> - $n, m$ 为 $5 \times 10^5$，$x$ 为 $10^9$

