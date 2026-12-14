#pragma once
#include "StringIndex.hpp"

/** @brief Lowercase palindromic tree (Eertree); real palindrome nodes start at 0.
 * 中文：小写字母回文树；每个不同的非空回文对应一个普通节点，编号从 0 开始。
 * @details ROOT=-1 has length 0; ODD_ROOT=-2 has length -1; NONE=-3 means missing.
 * 中文：ROOT=-1 表示长度 0 的根；ODD_ROOT=-2 表示长度 -1 的辅助根；NONE=-3 表示缺失。
 * Construction is O(26*n) time/space for this fixed alphabet; occurrence aggregation is O(nodes).
 * 中文：固定字母表下构建的时间和空间为 O(26*n)，次数汇总为 O(节点数)。 */
class PAM {
public:
    static constexpr int ROOT=xk::str::ROOT, ODD_ROOT=xk::str::ODD_ROOT, NONE=xk::str::NONE;
    struct Node {
        /// Transitions wrapping a palindrome in a letter; NONE if absent. / 两端添加同一字符的转移；缺失为 NONE。
        array<int,26> next;
        /// Palindrome length; roots have lengths 0 and -1. / 回文长度；两根分别为 0 和 -1。
        int len=0;
        /// Longest proper palindromic suffix node. / 最长真回文后缀的节点编号。
        int link=ROOT;
        /// Overlapping occurrences, valid after build_counts(). / 可重叠出现次数，build_counts() 后有效。
        ll count=0;
        /// Zero-based ending position of the first occurrence. / 首次出现的末尾位置，从 0 开始。
        ll first_end=-1;
        Node(){next.fill(NONE);}
    };
    /// suffix[i] is the longest palindromic suffix of text[0..i]. / suffix[i] 是 text[0..i] 的最长回文后缀节点。
    vector<int> suffix;
    /// Current longest palindrome suffix; ROOT for empty text. / 当前最长回文后缀节点；空文本为 ROOT。
    int last=ROOT;
private:
    Node empty_root, odd_root;
    vector<Node> nodes;
    vector<ll> endpoint;
    string text;
    bool ready=true;
    Node& mutable_node(int id) {return id==ROOT?empty_root:(id==ODD_ROOT?odd_root:nodes[id]);}
    int extendable(int state,ll position) const {
        while(true){
            ll left=position-1-node(state).len;
            if(left>=0 && text[left]==text[position])return state;
            state=node(state).link;
        }
    }
public:
    /// @brief Builds from a lowercase string; constructor also aggregates counts.
    /// 中文：从小写字符串构造回文树，并汇总出现次数。
    explicit PAM(const string& s="") {
        empty_root.len=0;empty_root.link=ODD_ROOT;
        odd_root.len=-1;odd_root.link=ODD_ROOT;
        xk::str::check_lowercase(s);for(char c:s)add(c);build_counts();
    }
    /// @brief Reads node metadata; accepts both virtual root IDs. Counts are stale after add() until rebuilt.
    /// 中文：读取节点信息，支持两个虚根编号；add() 后 count 须重建才有效。
    const Node& node(int id) const {
        if(id==ROOT)return empty_root;if(id==ODD_ROOT)return odd_root;
        if(id<0 || id>=(int)nodes.size())throw out_of_range("invalid PAM node");return nodes[id];
    }
    /// @brief Number of distinct nonempty palindromes, excluding both roots.
    /// 中文：不同非空回文的数量，不包含两个虚根。
    int size() const {return (int)nodes.size();}
    /// @brief Appends one lowercase character and returns the longest suffix-palindrome node ID.
    /// 中文：追加一个小写字符，返回当前最长回文后缀的节点编号。
    int add(char c) {
        int symbol=xk::str::lowercase_symbol((unsigned char)c);text.push_back(c);ready=false;
        ll position=(ll)text.size()-1;int parent=extendable(last,position);
        int target=node(parent).next[symbol];
        if(target==NONE){
            Node fresh;fresh.len=node(parent).len+2;fresh.first_end=position;
            if(fresh.len==1)fresh.link=ROOT;
            else fresh.link=node(extendable(node(parent).link,position)).next[symbol];
            assert(fresh.link!=NONE);
            target=(int)nodes.size();nodes.push_back(fresh);endpoint.push_back(0);
            mutable_node(parent).next[symbol]=target;
        }
        last=target;++endpoint[target];suffix.push_back(last);return last;
    }
    /// @brief Recomputes overlapping occurrences; repeatable, O(nodes). Virtual root counts are kept zero.
    /// 中文：重新计算允许重叠的出现次数，可重复调用，O(节点数)；虚根 count 保持 0。
    void build_counts() {
        for(int i=0;i<size();++i)nodes[i].count=endpoint[i];
        for(int i=size()-1;i>=0;--i)if(nodes[i].link>=0)nodes[nodes[i].link].count+=nodes[i].count;
        ready=true;
    }
    /// @brief Returns counts indexed by real node ID, rebuilding lazily in O(nodes).
    /// 中文：返回按普通节点编号排列的出现次数，必要时在 O(节点数) 内重建。
    vector<ll> occurrences() {
        if(!ready)build_counts();vector<ll> result;result.reserve(nodes.size());
        for(const auto& p:nodes)result.push_back(p.count);return result;
    }
    /// @brief Restores the represented nonempty palindrome in O(its length).
    /// 中文：以 O(回文长度) 还原某个普通节点表示的非空回文字符串。
    string palindrome(int id) const {
        if(id<0)throw out_of_range("palindrome() expects a real node");
        const auto& p=node(id);return text.substr(p.first_end-p.len+1,p.len);
    }
};
