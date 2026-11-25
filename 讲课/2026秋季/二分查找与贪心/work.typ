#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *
#show: codly-init.with()
#codly(languages: codly-languages)

#set page(
  "presentation-4-3",
  header: [
    #set align(center)
    第三次培训：*二分查找 贪心*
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
    二分查找 贪心
  ]\ \ \ \
]

#pagebreak()
#text(2em)[
  = 复习
  == DFS 深度优先搜索
  一个 $N times M$ 的方格棋盘，每一次可以向周围四个方向走一格，如果写的是 `·` 说明可以走，`#` 说明不能走，问从左上角能否走到右下角？
  #text(0.8em)[
    ```cpp
    bool vis[N][M]; // 标记是否走过，标记是否是不能走的
    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0}; // 四个方向走法
    void dfs(int x, int y) {
      if(x == N - 1 && y == M - 1) return cout << "Yes!\n", void();// 走到了
      for(int i = 0; i < 4; i ++) {
        int nx = x + dx[i], ny = y = dy[i];
        if(nx >= 0 && nx < N && ny >= 0 && y < M && vis[nx][ny] == false)
          vis[nx][ny] = true, dfs(nx, ny); 
      }
    }
    ```
  ]
  == BFS 广度优先搜索
  同一个问题，BFS 的特点就是排队结算，而 DFS 则是走到了就先都走完，于是 BFS 就需要一个东西来维护顺序，这里提供一个写法
  #text(0.78em)[
    ```cpp
    bool vis[N][M]; // 标记是否走过，标记是否是不能走的
    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0}; // 四个方向走法
      vector<pair<int, int>> BFS();
      BFS.push_back({0, 0}); int s = 0;
      for(; s < ssize(BFS); s ++) {
        int x = BFS[s].first, y = BFS[s].second;
        if(x == N - 1 && y == M - 1) return cout << "Yes!", void();
        for(int i = 0; i < 4; i ++) {
          int nx = x + dx[i], ny = y + dy[i];
          if(nx >= 0 && nx < N && ny >= 0 && y < M && vis[nx][ny] == false)
            vis[nx][ny] = true, BFS.push_back({nx, ny});
        }
      }
    ```
  ]
]

#pagebreak()

#text(2em)[
  = 二分查找
  === 引子问题：
  给定一个单调不递减的正整数数组 $A=(a_0,a_1,dots,a_(N-1))$ 和一个正整数 $X$，问第一个大于等于 $X$ 的 $a$ 的下标和其对应的数字.

  朴素的想法肯定是：
  #text(0.8em)[
    ```cpp
    for(int i = 0; i < N; i ++) if(A[i] >= X) {
      ans = i; break;
    } cout << i << ": " << A[i] << '\n';
    ```
  ]

  那么有没有更好的方法呢？\
  小时候一定都学过一个方法，就是每一次询问中间位置的东西，然后考虑大小关系再问对应的两侧的数值。\
  那么不会写代码怎么办呢？

  没关系，C++ 非常贴心的提供了两个函数，用于做这种事情，分别是 `lower_bound()` 和 `upper_bound()`

  让我们看看用法：
  #text(0.8em)[

    ```cpp
    int i = lower_bound(A.begin(), A.end(), X) - A.begin();
    int ai = *lower_bound(A.begin(), A.end(), X);
    ```
  ]
  `upper_bound()` 与之类似，其原本的返回值是找到的位置的迭代器，那么减去数组首位置就可以得到相对位置了，也就是下标；套星号就是解引用，就可以取出对应的值。

  如果你看上面这个不太懂的话，就记住这个用法就行了！第一个用法中，如果没有值，那么返回的 $i$ 是数组长度，而第二个用法则会报错。\
  这里 `lower_bound()` 是大于等于，另一个是 纯大于.

  那么原始的写法呢？这里给一个参考实现，也是整数二分的常见写法：
  ```cpp
  int ok = N, ng = -1;
  while(abs(ok - ng) > 1) {
    int mid = ok + ng >> 1; // 等价于 (ok + ng) / 2
    bool check = A[mid] >= X;
    (check ? ok : ng) = mid;
  }
  cout << ok;
  ```
  好的喵，我们已经说完整数二分了，那么小数二分呢？
]

#pagebreak()

#text(2em)[
  考虑下面这个问题：\
  给定一个单调递增的函数 $F(x)$ 和一个实数 $Y$，求 $F(X) = Y$ 的根，保证根在 $(0, N]$，其中，我们认为当答案精确到 $10^(-3)$ 时即可通过.

  如果一个函数是单调递增的，那么二分一个 $x$，考虑 $F(x)$ 与 $Y$ 的关系即可，看上去和整数二分区别不大对么？但是实际上，小数二分的一般写法是使用二分次数来限制，主要是限制精确的位数，这里是例子：
  ```cpp
  int iterations = 100; // 二分的次数
  double ng = 0.0f, ok = 1.0f * N;
  while(iterations --) {
    double mid = std::midpoint(ok, ng);
    (check(mid) ? ok : ng) = mid;
  } cout << fixed << setprecision(4) << ok << '\n';
  ```
  例子一例：\
  给定 $N$ 个学生与他们的身高序列 $H$，给定 $Q$ 次查询：
  - 每次给定一个数 $X$，问有多少不比 $X$ 低的学生？
  #link("https://atcoder.jp/contests/abc231/tasks/abc231_c")
]

#pagebreak()

#text(2em)[
  #text(0.8em)[
    ```cpp
    ll N, Q; cin >> N >> Q;
    vec<ll> H(N); rep(i, N) cin >> H[i];
    sort(all(H));
    rep(i, Q) {
      ll X; cin >> X;
      int idx = lower_bound(all(H), X);
      wt(N - idx);
    }
    ```
  ]
]

#pagebreak()

#text(2em)[
  = 二分答案
  可以说是最常见的应用了，常见于某个约束下取最值的问题.

  当你注意到约束是单调的，就可以使用该方法，可以理解为是刚刚二分查找，只不过这里查找的是答案约束.

  例子一例：\
  给定该商店的税率 $t$，给定正整数 $N$，对于一个价格为正整数 $A$ 的商品，其税后价格是正整数 $floor((t + 100) / 100 times A)$，询问所有自然数里从小到大第 $N$ 个不会在税后价格中出现的价格？\
  #link("https://atcoder.jp/contests/arc118/tasks/arc118_a")
]

#pagebreak()

#text(2em)[
  首先我们有税后价格和税前价格是单调的：$ F(A) = floor((t + 100) / 100 times A) $ 所以显然 $A$ 越大 $F(X)$ 越大，单调递增的.

  我们要求的其实就是，最小的 $X$，使得 $[1,X]$ 里面这些数有至少 $N$ 个不能被表示.

  在某个约束下找最值，正是二分答案.

  那么能在 $[1,X]$ 里被表示的数，其实就是满足 $F(A) <= X$ 的所有比 $A$ 小的数字，化简这个不等式得到： $ floor((t + 100) / 100 times A) <= X <==> (t+100)/100 times A < X + 1 $
  因为 $x <= floor(x) < x + 1$，这是下取整函数的经典化简.

  于是可以解得最大的 $ A_(max) = floor((100(X + 1) - 1) / (100 + t)) $
  因为 $A_(max) < N / D$ 的最大整数就是 $A_(max) = floor((N - 1) / D)$.

  那么不能被表示的数目就是 $X - A_(max)$.

  ```cpp
  INT(t); LL(N);
  auto ck = [&](ll x) -> bool {
    ll A_max = (100 * (x + 1) - 1) / (100 + t);
    return x - A_max >= N;
  };
  wt(cp::binary_search(ck, LINF, 0)); // check, OK, NG
  ```
  其中，`binary_search` 就是我们刚刚的那个二分模板.

  例2:\
  给你 $N$ 个餅（mochi，麻糬），其大小序列 $A$ 是不降序的.\
  如果你有两个餅，大小分别是 $a, b$，你可以用他们做一个鏡餅（kagamimochi，叠放的麻糬），当且仅当 $a<=b/2$ 的时候.\
  问最多能做多少鏡餅？\
  #link("https://atcoder.jp/contests/abc388/tasks/abc388_e")
  \ \ \ \ \ \ \ \ \ \
  这个题的目的其实是为了引入如何观察答案的单调性！

  首先是本题其实不用二分就可以写，但是用二分可以少思考很多.

  那么这道题的单调性是什么呢？\
  如果可以做成 $K$ 个 kagamimochi 的话，那么是不是一定可以做成 $K-1$ 个？\
  如果不能做成 $K$ 个 kagamimochi 的话，那么是不是一定不能做成 $K+1$ 个？\

  如果满足上述两个条件的话，就可以说是满足单调性了！

  因为答案满足一定单调的，于是可以二分，后面的就留给各位思考吧！

  例3:\
  你拥有三个字母 A、B、C，个数分别是 $a, b, c$，你可以用三个字母来办比赛，比赛种类有：
  - AAC, ABC, ACC
  请你找出最多的可以办的比赛数.
  #link("https://atcoder.jp/contests/abc422/tasks/abc422_c")

  \ \ \ \ \ \ \ \
  这个题其实不难看出满足单调性，那么考虑二分能办的比赛数量.

  能办 $K$ 场，肯定能办 $K - 1$ 场，因为任意去掉一个原本有的就行.

  办不了 $K$ 场，肯定也办不了 $K + 1$ 场，因为如果能办 $K + 1$ 场的话，去掉一场之后肯定 $K$ 场也可以.

  所以现在就考虑，如何验证能不能办 $K$ 场？

  观察比赛的样式，每种比赛必须有一个 A，一个 C，剩下一个随意.

  所以那么就是至少有 $K$ 个A和C，剩下的所有字母加起来还得有 $K$ 个.

  那么代码就很好写了！


  #text(0.8em)[
    ```cpp
    ll A, B, C; cin >> A >> B >> C;
    auto ck = [&](ll x) -> bool {
      if(A < x || C < x) return false; // A >= x && C >= x
      if(B + A + C - 2 * x < x) return false; // B + (A - x) + (C - x) >= x
      return true;
    };
    ll ok = 0, ng = 1LL << 60;
    while(llabs(ok - ng) > 1) {
      ll mid = ok + ng >> 1;
      (ck(mid) ? ok : ng) = mid;
    }
    cout << ok << "\n";
    ```
  ]

  \ \ \ \
  例4:\
  高桥先生来到整数商店来买整数.\
  给定常数 $A, B$，和高桥先生拥有的钱 $X$.\
  可供购买的整数是 $[1, 10^9]$，整数 $N$ 的价格是 $A times N +B times d(N)$，其中 $d(X)$ 表示 $X$ 十进制下的位数.\
  请你告诉我高桥先生能买到的最大的数字！
]

#pagebreak()

#text(2em)[
  本例题旨在引入证明答案单调性.

  如果我们想要二分最终能够买到的最大的数字，那么肯定要证明，更大的数字的价格，一定不小于更小的数字.

  考虑价格函数中的变量，显然是 $N$ 和 $d(N)$，那么分两种情况考虑：
  - 相同位数的情形，如果 $X > Y$，因为 $A$ 是正整数，所以当后半部分一样的时候，$X > Y$ 肯定有 $f(X) > f(Y)$
  - 位数有差异的情形，如果 $X > Y$ 且 $d(X) > d(Y)$，因为 $A, B$ 都是正整数，那么肯定也有 $f(X) > f(Y)$.

  那么这个题就是很单纯的二分答案了.
  #text(0.8em)[
    ```cpp
    auto ck = [&](ll x) -> bool {
      if(A * x + B * size(to_string(x)) >= X) return true;
      return false;
    };
    ```
  ]
]

#pagebreak()

#text(2em)[
  = 三分
  这个作为比较进阶的内容，就先不多涉及了

  简单来讲，就是可以求单峰函数极值点的方法，换句话说就是可以求出一个单峰函数二阶导数的零点.

  #image("Using1.jpg", width: 40%)

  具体的实现，原理等，各位可以上网查阅，这里不做解释.
]

#pagebreak()

#text(2em)[
  = 贪心
  这其实是一个相当大的专题，并没有本身的模板或是什么，而是一种思想，在相当多算法中都有体现。

  比较经典的一些例子：`Dijkstra` 最短路算法，`Kruskal` 与 `Prim` 求最小生成树.

  让我们先来考虑下面这个问题！\
  给定一个自然数 $N$ 和两个人能玩的轮次 $S$，小 X 和 小 K 能做的操作都是：
  - 选择 $N$ 的一个质因子 $d$，然后将 $N := N / d$ \
  小 X 希望最后的 $N$ 尽可能大，而小 K 希望最后的 $N$ 尽可能小，其中，小 X 先手.
]

#pagebreak()

#text(2em)[
  那么我们知道的是，一个自然数 $N$ 可以被表示为 $ N = Pi_(i=1)^k p_i^e_i $
  也就是有唯一的质因数分解，那么每一次 小 X 一定会除最小的质因子，而 小 K 一定会除最大的质因子.

  所以我们只需要对 $N$ 做质因数分解，然后模拟这个过程就行了！
]
#pagebreak()
#text(2em)[
  #text(0.8em)[
    ```cpp
    #define rep(i, N) for(int i = 0; i < (N); i ++)
    int N, S; cin >> N >> S;
    vector<int> ps;
    for(int i = 2; i * i <= N; i ++) {
      while(N % i == 0) {
        ps.push_back(i);
        N /= i;
      }
      if(N == 1) break;
    }
    int L = 0, R = ssize(ps);
    rep(i, S) {
      if(i % 2 == 0) L ++; // 也可以写成 L = S / 2 + (S % 2 == 0);
      else R --; // R = S / 2;
    }
    ll ans = 1;
    for(int i = L; i < R; i ++) ans *= ps[i];
    cout << ans; 
    ```
  ]

  你是不是疑惑？这里的 ps 为什么不排序？！

  但是显然的是，筛质因数的时候已经从小到大排序了，所以这里不需要再排序了。

  而这个我们思考到 小 X 一定会先去小的，小 K 一定会先去大的，这便是贪心！
  \ \ \ \ \ \ \ \ \

  接下来我们介绍一个经常会在贪心中用到的容器`priority_queue`

  堆常用到的用法如下：

  `priority_queue<数据类型> 堆名字` \
  `priority_queue<数据类型, vector<数据类型>, greater<数据类型>>`

  分别是大根堆和小根堆，他的常用用法有：

  `push(), top(), pop()` 分别是，加入元素，取出堆顶，去除堆顶

  ```cpp
  priority_queue<int> bigpq;
  priority_queue<int, vector<int>, greater<int>> smlpq;
  pq.push(C);
  int t = pq.top();
  pq.pop();
  ```

]
#pagebreak()
#text(2em)[
  例题一例：\
  给定 Q 次操作，分为两种：
  - 往序列尾插入一个给定的数字 $X$。
  - 查询当前序列中第一个大于等于 $K$ 的数字输出，保证查询操作给定的 $K$ 一定递增，保证查询时一定存在这样的数字。

  那么其实很容易想到，已经小于 $K$ 的数字一定不会产生影响了，所以考虑使用最小堆来维护序列，每一次查询的时候只需要把小于 $K$ 的数字都扔掉即可！
]
#pagebreak()

#text(2em)[
  #text(0.8em)[
    ```cpp
    #define rep(i, N) for(int i = 0; i < (N); i ++)
    priority_queue<int, vector<int>, greater<int>> pq;
    rep(i, Q) {
      int op; cin >> op;
      if(op == 1) {
        int X; cin >> X;
        pq.push(X);
      } else {
        int K; cin >> K;
        while(pq.top() < K) pq.pop();
        cout << pq.top() << '\n';
      }
    }
    ```
  ]
  这样就可以了！
  \ \ \

  例2:\
  给定数字 $N, K$ ，一开始你有一个数字 $1$，你每一次可以做下列两个操作中的一个，一共 $N$ 次，求最小化的最后数字：
  - 将你的数字双倍
  - 将你的数字加上 $K$
  #link("https://atcoder.jp/contests/abc076/tasks/abc076_b")
]

#pagebreak()

#text(2em)[
  显然是，在双倍和 $+K$ 中选择对答案贡献小的.
  #text(0.8em)[
    ```cpp
    ll N, K; cin >> N >> K;
    ll x = 1;
    REP(i, N) {
      if(x * 2 < x + K) x *= 2;
      else x += K;
    }
    cout << x << '\n';
    ```
  ]
  例3:\
  给定 $N$ 个物品和 $N$ 个盒子，每个物品有重量 $w_i$ 和 起初所在的盒子 $p_i$，你可以做下面的操作任意次（可以是零），问让每个盒子都有且仅有一个物品的最小代价：
  - 你可以任选任意一个盒子里面的任意一个物品，移动到任意一个盒子，对代价的贡献是移动的物品的重量. \ \
  因为一个盒子只能最终放置一个物品，所以显然我们要把超过一个物品的盒子里面移动到只剩下一个物品.

  不难想到只需要保留最重的，其余都移动掉即可.

  接下来就是写代码了，这里给出一种比较聪明的实现.

  #text(0.8em)[
    ```cpp
    ll N; cin >> N;
    vec<ll> A(N); rep(i, N) cin >> A[i];
    vec<ll> W(N); rep(i, N) cin >> W[i];
    vec<ll> mx(N, -1);
    ll SumW = 0;
    rep(i, N) {
      SumW += W[i];
      // mx[A[i] - 1] = W[i] > mx[A[i] - 1] ? W[i] : mx[A[i] - 1];
      chmax(mx[A[i] - 1], W[i]); 
    }
    rep(i, N) if(mx[i] != -1) SumW -= mx[i];
    cout << SumW << "\n";
    ```
  ]

  思考题：\
  #link("https://atcoder.jp/contests/arc185/tasks/arc185_b")

  和 ICPC2025 Wuhan Reg 签到题很像.
]

