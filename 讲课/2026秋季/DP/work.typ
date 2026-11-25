#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *
#show: codly-init.with()
#codly(languages: codly-languages)

#set page(
  "presentation-4-3",
  header: [
    #set align(center)
    第五次培训：*动态规划（Dynamic Programming）*
    #line(length: 100%)
  ],
  footer: [
    #line(length: 100%)
    By --- Nil
  ],
  numbering: "1",
)


#set text(lang: "zh", font: "Maple Mono")
#set heading(numbering: "I.")

#place(center, dy: 40%)[
  #text(
    size: 4em,
    weight: "extrabold",
  )[
    动态规划入门（Introduction of Dynamic Programming）
  ]\ \ \ \
]

#pagebreak()

#text(size: 2em)[
  = 什么是动态规划
  动态规划是一种通过把原问题分解为相对简单的子问题的方式求解复杂问题的方法．
  #align(right)[—— OI WIKI]

  现在不需要记住这段话。我们先看几个例子，再回来理解它

  在本次课程中，我们会尝试：用状态描述一个子问题，利用已经求出的状态计算新的状态，并保存结果，避免重复计算。

  所以需要注意的是，这里的动态规划并不是运筹学定义下的动态规划，而是一种更广泛的，寻找递推或递归关系的解决问题的思想.
]

#pagebreak()

#text(size: 2em)[
  = 感受递推
  其实我们身边有非常多的递推与递归关系的例子，比如：
  - 高中学的数列，由递推关系求前 $N$ 项和公式，或反之
  - 斐波那契数列
  - 杨辉三角（二项式系数）

  在这里，算法与数学体现了截然不同的两条路：
  - 数学更倾向于使用一个优雅的公式描述答案，把更多的脑力运用在化简上。
  - 而计算机更倾向于找到化简和计算中的平衡点

  这里我们用一个例子来解释，斐波那契数列的递推公式我们都知道，是：
  $ F(1) = 1, space F(2) = 1, space F(N) = F(N - 1) + F(N - 2) "where" N > 2 $
  那么你能求其通项公式么？
]

#pagebreak()

#text(size: 2em)[
  有些记性比较好且课外积累很多的同学可能能答出来，答案是：
  $ F_n = (((1+sqrt(5))/2)^n - ((1-sqrt(5))/2)^n) / (sqrt(5)) $
  但是显然推导这个式子比使用上面的通项公式计算要困难许多对吧，当然你可以使用生成函数推导出这东西.

  所以作为一个计算机使用者，你肯定会选择写一个代码来帮助你计算，如果你学过之前课程的搜索，你应该能写出下面这个求 $F_n$ 的代码：
  #text(size: 0.8em)[
    ```cpp
    long long fib(int n) {
      if(n == 1 || n == 2) return 1;
      else return fib(n - 1) + fib(n - 2);
    }
    ```
  ]
]

#pagebreak()

#text(size: 2em)[
  下述图片展示了当你计算 `fib(5)` 的过程：
  #align(center)[#image("fib.jpeg", width: 60%)]
  你会观察到，`fib(5)` 会重复计算很多过程量，所以计算 $F_n$ 的时空复杂度并不是 $O(N)$ 的.

  那么有没有优化呢？
]

#pagebreak()

#text(size: 2em)[
  人脑是有记忆的，计算机也有，那么我们是不是可以尝试把求过的值记录下来？如果可以的话，重复的值就只会被计算一次！

  显然可以，代码是这样的：
  #text(size: 0.7em)[
    ```cpp
    long long memery[10000];
    memory[1] = 1;
    memory[2] = 1;
    long long fib(int n) {
      if(memory[n] != 0) return memory[n];
      long long ans = fib(n - 1) + fib(n - 2);
      return ans;
    }
    ```
  ]
  当然这里有一些 trick（技巧），我们使用了 $0$ 来标记没有被计算过的数值，这是因为斐波那契序列中没有值为 $0$ 的元素，所以你不总是需要使用 `没有数` 来存储没有值的值。
]

#pagebreak()

#text(size: 2em)[
  Fun Fact：有趣的是，某些语言确实有数字常量 `NAN`，表示 `不是数字` 或者说 `没有数字`.  在我个人看来，这样的方式显然更加工程安全`：）`

  当然，算法竞赛并不要这么严谨，所以使用这样的 trick 也无可厚非.

  于是你知道了，如果你知道一个序列的逐项递推公式，那么你可以通过 $O(N)$ 的复杂度，计算序列的前 $N$ 项！

  当然你也可以写成这个样子！
  #text(size: 0.8em)[
    ```cpp
    long long fib[10000];
    fib[1] = 1, fib[2] = 1;
    for(int i = 3; i <= N; i ++) {
      fib[i] = fib[i - 1] + fib[i - 2];
    }
    ```
  ]
]

#pagebreak()

#text(size: 2em)[
  当然我知道你们在想什么，难道这就是动态规划么？

  这当然不是动态规划！甚至一开始的时候，我并没有打算把前面那些内容加入到这次培训里。

  但是这个例子很好，至少它展示了我们把大问题化为小问题的过程，这是 OI WIKI 给我们的 DP 的定义对吧！

  那么接下来让我们正式开始吧！
]

#pagebreak()

#text(size: 2em)[
  = 动态规划
  == 部分和 DP
  这可能有我个人的原因在，但是我实在不认同绝大多数网上或实体教材中将背包问题单独择出来作为一个 DP 专题甚至放在 DP 的第一个讲解内容这件事。\
  当然我想说的是，背包问题在不同约束下实际上是很多种的 DP 问题，而最容易的那几个是部分和 DP 的子集，于是这里，我将部分和 DP 放在讲解的第一个部分。

  一次培训肯定涵盖不了 DP 的所有种类，DP 的种类远超你的想象，其余的也只能等你们自行学习了，现在，让我们一步一步来吧！

  \ \

  === 定义
  部分和 DP 是形如 `dp[N][S]` 的定义方式，表示对于序列 $A = {A_1, A_2, A_3, dots, A_N, dots, A_M}$，考虑到前 $N$ 项，某种东西的集合是 $S$ 时候的答案。

  你肯定看不懂这个定义，但是我确实要给一下，接下来让我们来看个例题，这也是这个 DP 的名字来源。
  #image("bufenhe.png", width: 100%)
  那么这里我们的二维数组 `dp[n][s]` 就表示：
  - 前 $n$ 个数能否凑出 $sum A = s$ 的情况？
  这个数组是一个布尔数组。让我来画一个转移的图！
]

#pagebreak()

#text(size: 2em)[
  #image("bufenhe2.jpeg")
]

#pagebreak()

#text(size: 2em)[
  那么这幅图可以告诉我们什么呢？

  从 `dp[i - 1]` 转移到 `dp[i]` 的时候，是不是只需要考虑加入 $A_i$ 的过程呢？

  在考虑添加 $A_i$ 的时候能凑出什么新的和的时候，只需要考虑 `dp[i - 1]` 里所有能凑出的和即可！

  于是我们可以写出转移方程（递推式子）了：
  $ "dp"[i][x] = "true", space "where" "dp"[i - 1][x - A_i] = "true" $
  代码可以这样：
  #text(size: 0.8em)[
    ```cpp
    bool dp[1000][1000]{false};
    for(int i = 0; i < N; i ++) for(int s = 0; s <= S; s ++) {
      if(dp[i - 1][s] && s + A[i] <= S) dp[i][s + A[i]] = true;
    }
    cout << (dp[N - 1][S] ? "Yes" : "No");
    ```
  ]
]

#pagebreak()

#text(size: 2em)[
  那么我们改动一下这个题呢？把题目改成：
  - 能够凑成 $S$ 的方案数？

  仔细思考一下，就会发现，只需要简单的将布尔数组换成正常的数组，转移改成：$"dp"[i][s + A[i]] += "dp"[i - 1][s]$。

  为什么呢？这个留给各位自己思考。

  这部分便是动态规划最有意思的部分。

  一些例题或拓展：
  #link(
    "https://sistinefibel-2006.github.io/post/gen-%20Nachia%20DP%20-bo-ke-xue-DP-1%20-%20-bu-fen-he-DP.html",
  )[我的个人博客-部分和动态规划]

  接下来让我们来讲解两个背包问题：
  - 01 背包问题（有限背包问题）
  - 完全背包问题（无限背包问题）
]

#pagebreak()

#text(size: 2em)[
  === 部分和 DP : 01 背包问题
  ==== 题目描述
  #block()[
    给你 $N$ 个物品，每个物品有重量 $W_i$ 与价值 $V_i$，你的背包最多承受 $M$ 总重量的物品，请你求出你最多能装多少价值的物品？
  ]
  
]
