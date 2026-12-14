# 字符串模板 / String templates

字符串位置、普通节点、模式串编号均从 **0** 开始；区间统一为 **[l,r)**。
String positions, real node IDs and pattern IDs are **zero-based**; ranges are **half-open**.

- `ROOT=-1`：独立存储的根，不占用数组下标。 / The root is stored separately from real nodes.
- `NONE=-3`：不存在的节点或链接，不能写 `if (v)` 判断存在性，请用 `v != T::NONE`。 / Missing node/link; test against NONE rather than treating IDs as booleans.
- PAM 另有 `ODD_ROOT=-2`，表示长度为 −1 的辅助根；主根仍是 −1。 / PAM additionally needs a length-minus-one root; its main root remains −1.
- 不可访问 `array[-1]`；使用 `node(ROOT)`，SAM 则使用 `next_state` / `state_length` / `suffix_link`。 / Never index arrays with negative IDs; use the root-aware accessors.
- Trie、AC、SAM、PAM 限定 `a..z`，非法字符抛出 `invalid_argument`；其余模板按字节处理，UTF-8 字符可能占多个字节。 / Automata accept lowercase ASCII only; the other algorithms operate on bytes, not Unicode code points.

| 头文件 / Header | 接口 / Interface | 用途和复杂度 / Purpose and complexity |
|---|---|---|
| `KMP.hpp` | `KMP(s)`, `kmp_find_all(text,pattern)` | 前缀函数 O(n)、完整匹配 O(n+m) / prefix function and matching |
| `Zalgorithm.hpp` | `Z(s)` | Z 数组，Z[0]=n，空串返回空数组，O(n) / Z-function |
| `Manacher.hpp` | `manacher(s)`, `manacher_even(s)` | 奇数、偶数回文半径，O(n) / odd and even palindrome radii |
| `Trie.hpp` | `Trie` | 字典树，插入/查找/计数 O(串长) / multiset trie |
| `AhoCorasick.hpp` | `AhoCorasick` | 多模式匹配，构建 O(26×节点数) / multi-pattern matching |
| `PAM.hpp` | `PAM(s)` | 不同回文与出现次数，固定字母表下构建 O(n) / palindromic tree |
| `SAM.hpp` | `SAM(s)` | 子串自动机，构建 O(n) / suffix automaton |
| `SuffixArray.hpp` | `SA(s)` | 后缀数组及相邻 LCP，倍增 O(n log n) / suffix array and adjacent LCP |
| `SuffixArrayLCP.hpp` | `SuffixArrayLCP(s)` | O(n log n) 构建/空间，O(1) LCP 与子串比较 / suffix RMQ |
| `RollingHash.hpp` | `RollingHash(s)` | 模 2^61−1 的概率哈希 / probabilistic rolling hash |
| `StringIndex.hpp` | `xk::str::ROOT/ODD_ROOT/NONE` | 共享编号约定，其他自动机自动引入 / shared index conventions |

## 字典树 / Trie

```cpp
#include "templa/STR/Trie.hpp"
Trie trie;
int first = trie.insert("a"); // 0: ordinary node / 普通节点
trie.insert("abc");
trie.insert("abc");
auto copies = trie.count("abc");       // 2
auto prefixes = trie.count_prefix("a"); // 3
int root = trie.find("");              // -1
int missing = trie.find("z");          // Trie::NONE (-3)
int child = trie.node(Trie::ROOT).next[0]; // 0
```

支持重复词和空串；`find` 查询路径是否存在，判断完整词请用 `count`。
Duplicates and empty words are supported. `find` checks a path; `count` checks complete words.
`node(v).pass` 为前缀计数，`terminal` 为完整词计数，`parent` 为父节点；根的 parent 为 NONE。
Node fields contain prefix counts, exact-word counts and parent IDs; the root's parent is NONE.
`size()` 仅包含普通节点；当前没有删除操作。 / Size excludes ROOT; deletion is not provided.

## AC 自动机 / Aho–Corasick

```cpp
#include "templa/STR/AhoCorasick.hpp"
AhoCorasick ac;
int a = ac.add_pattern("aba"); // pattern ID 0 / 模式编号 0
int b = ac.add_pattern("ba");  // pattern ID 1 / 模式编号 1
ac.build();                   // optional: queries build lazily / 查询也会自动构建
auto counts = ac.match_counts("ababa"); // {2,2}
ac.find_all("ababa", [&](ll start, int id) {
    // start is zero-based; overlapping matches included.
    // start 从 0 开始，允许重叠；在此处理模式 id 的一次匹配。
});
int state = AhoCorasick::ROOT;
state = ac.step(state, 'a');
```

`match_counts` 在构建后为 O(文本长+节点数+模式数)，按模式编号返回计数。
After building, counting takes O(text length + nodes + patterns) and returns counts in pattern-ID order.
`find_all` 在构建后为 O(文本长+匹配数)；重复模式拥有不同 ID，空模式匹配每个边界 0..n。
Reporting takes O(text length + matches); duplicate patterns have separate IDs, and empty patterns match all boundaries.
允许继续 `add_pattern`，下一次查询自动重建；`failure` 数组须在 build 后读取。
Adding patterns invalidates cached transitions; queries rebuild automatically. Read failure links after building.
`node(v).next` 始终是原 trie 边，缺边为 NONE；完整自动机转移请调用 `step`，失配可能返回 ROOT。
Raw trie edges retain NONE for missing edges; use step for completed transitions, which may return ROOT.

## 回文树 / Palindromic tree

```cpp
#include "templa/STR/PAM.hpp"
PAM pam("ababa");
auto counts = pam.occurrences();
for (int v=0; v<pam.size(); ++v) {
    auto length = pam.node(v).len;
    auto link = pam.node(v).link;
    auto count = counts[v];
    // pam.palindrome(v) restores the string in O(length).
    // pam.palindrome(v) 可在 O(回文长度) 内还原该节点对应字符串。
}
pam.add('b');
pam.build_counts(); // refresh node(v).count / 刷新节点出现次数
```

普通节点一一对应不同的非空回文；`suffix[i]` 对应 `s[0..i]` 的最长回文后缀。
Each real node represents one distinct nonempty palindrome; suffix[i] is the longest palindrome suffix ending at i.
`last` 是当前最长回文后缀节点；空文本时为 ROOT。`first_end` 是首次出现的末尾位置。
Last identifies the current longest palindrome suffix (ROOT for empty text); first_end records its first ending position.
ROOT 长度 0、链接到 ODD_ROOT；ODD_ROOT 长度 −1、链接到自身；两根 count 保持 0。
The empty root links to the length-minus-one root, which links to itself; root counts stay zero.
`add` 后 `node(v).count` 失效；`build_counts` 为 O(节点数)，可重复调用，`occurrences` 自动刷新。
Appending invalidates counts; rebuilding is linear and repeatable, and occurrences refreshes lazily.
批量追加时最后统一重建，避免每次重建造成平方复杂度。
For batch appends, aggregate once at the end to avoid quadratic total work.

## 后缀自动机 / Suffix automaton

```cpp
#include "templa/STR/SAM.hpp"
SAM sam("ababa");
auto count = sam.occurrences("aba"); // 2
ll v = sam.next_state(SAM::ROOT, 'a'-'a'); // first transition / 根的字符转移
sam.ins('b'-'a');
sam.build_counts(); // refresh siz/isend / 刷新次数和后缀标记
ll distinct = 0;
for (ll u=0; u<=sam.idx; ++u)
    distinct += sam.len[u] - sam.state_length(sam.pa[u]);
```

- `ch[v][c]`：普通状态的转移，c=0..25，缺失为 NONE。 / Real-state transitions; missing edges use NONE.
- `pa[v]`：suffix link，可能为 ROOT；根的链接通过 `suffix_link(ROOT)` 返回 NONE。 / Suffix links may target ROOT; ROOT links to NONE through the accessor.
- `len[v]`：状态表示的最大长度；`state_length(ROOT)=0`。 / Maximum represented length; ROOT has length zero.
- `siz[v]`：endpos 出现次数；`isend[v]`：是否表示当前文本后缀；追加后须重建。 / Occurrence counts and suffix-terminal flags; rebuild after appending.
- `pos[i]`：以第 i 个字符结尾的前缀状态；`prefix_state(k)` 按前缀长度查询，k=0 返回 ROOT。 / State of the prefix ending at i; prefix_state queries by length.
- `idx`：普通状态最大编号，空自动机为 −1；`pre`：整串对应状态，空文本为 ROOT。 / Largest real-state ID and whole-text state.
- `getpa()`：仅含普通节点的 suffix-link 树子节点；`root_children()` 单独返回根的孩子。 / Real-state suffix-link children and separate root children.

**旧代码迁移：根从 0 改为 −1，缺边从 0 改为 NONE，pos 不再存空前缀。**
**Migration: root 0 becomes −1, missing edge 0 becomes NONE, and pos no longer includes the empty prefix.**
`build_counts` 为 O(n)，可重复调用；空模式出现 n+1 次。批量追加后重建一次即可。
Rebuilding is linear and idempotent; empty patterns occur n+1 times. Rebuild once after batch appends.

## 后缀数组与 LCP / Suffix array and LCP

```cpp
#include "templa/STR/SuffixArrayLCP.hpp"
auto [sa,lcp] = SA("banana");
// sa = {5,3,1,0,4,2}; lcp = {1,3,0,0,2}.
SuffixArrayLCP index("banana");
auto length = index.suffix_lcp(1,3);       // 3: "anana" vs "ana"
auto common = index.substring_lcp(1,4,3,6); // 3: "ana" vs "ana"
int order = index.compare(0,3,1,4);        // +1: "ban" > "ana"
```

`lcp[i]` 比较 `sa[i]` 与 `sa[i+1]`；`rank[i]` 是后缀 i 在 sa 中的排名。
Adjacent LCP entries compare neighboring suffixes; rank maps a suffix position to its SA rank.
`sa/rank` 长 n，`lcp` 长 max(0,n−1)，不包含空后缀；查询允许位置 n，表示空后缀。
Arrays exclude the empty suffix; queries accept position n as the empty suffix.
支持所有字节，包括内嵌零和 128..255；按无符号字节比较。使用项目内倍增与 Kasai 算法，不依赖外部库。
All byte values are supported and compared unsigned. Project-owned doubling and Kasai algorithms require no external library.

## KMP 和回文半径 / KMP and palindrome radii

```cpp
#include "templa/STR/KMP.hpp"
#include "templa/STR/Manacher.hpp"
auto matches = kmp_find_all("aaaa", "aa"); // {0,1,2}, overlapping / 允许重叠
auto odd = manacher("aba");               // {1,2,1}
auto even = manacher_even("abba");        // {0,0,2,0}
```

空模式匹配所有边界 0..n。`KMP(s)[i]` 为 `s[0..i]` 的最长真前后缀长度。
Empty patterns match every boundary. The prefix function gives the longest proper border ending at i.
奇数半径包含中心：`[i-odd[i]+1,i+odd[i])`，长度 `2*odd[i]-1`。
Odd radii include the center and describe the above interval and length.
偶数半径中心在 i−1 与 i 之间：`[i-even[i],i+even[i])`，长度 `2*even[i]`。
Even radii are centered between i−1 and i and describe the above interval and length.

## 滚动哈希 / Rolling hash

```cpp
#include "templa/STR/RollingHash.hpp"
RollingHash a("banana"), b("band");
auto hash = a.get(1,4);           // "ana", [1,4)
auto common = a.LCP(b,0,6,0,4);   // 3
b.connect("ana");
```

`get` O(1)，`LCP` O(log(min(两段长度)+1))；所有实例共用基数。
Hash retrieval is constant time; LCP uses logarithmic binary search. Instances share a base.
`connect(h1,h2,len2)` 拼接哈希，超出当前幂表时使用快速幂；常量为 `RollingHash::mod/base`。
Hash concatenation falls back to exponentiation beyond cached powers; constants are class-scoped.
比较子串应同时比较长度；单模哈希可能碰撞。 / Compare lengths too; single-modulus hashes can collide.

## 展开和验证 / Expansion and validation

在源文件包含所需头文件后运行： / Include the required headers, then run:

```bash
bash insert.sh std.cpp submit.cpp
```

新增头文件均可独立 include，依赖递归展开。回归测试覆盖空串、节点 0、重复模式、在线追加、重建、随机对拍和长串：
Headers can be included independently and dependencies expand recursively. Regression tests cover empty strings, node zero, duplicates, appends, rebuilding, brute-force comparisons and long strings:

```bash
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined tests/string_templates.cpp -o /tmp/cp-string-tests
/tmp/cp-string-tests
```
