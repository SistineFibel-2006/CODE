#pragma once
#include "StringIndex.hpp"

/** @brief Lowercase suffix automaton: virtual root=-1, ordinary states=0..idx, missing=NONE (-3).
 * 中文：小写字母后缀自动机：虚根为 -1，普通状态为 0..idx，缺失为 NONE（-3）。
 * @details Arrays contain only ordinary states. Access root transitions through next_state(ROOT,c).
 * 中文：数组只存普通状态；根的转移通过 next_state(ROOT,c) 访问，禁止数组[-1]。
 * pos[i] is the state for text[0..i]. After ins(), build_counts() refreshes siz/isend in O(n).
 * 中文：pos[i] 是 text[0..i] 对应状态；ins() 后调用 build_counts() 在 O(n) 内刷新 siz/isend。 */
struct SAM {
    using I=ll;
    static constexpr I ROOT=xk::str::ROOT, NONE=xk::str::NONE;
    /// Suffix links of ordinary states, possibly ROOT. / 普通状态的 suffix link，可能指向 ROOT。
    vector<I> pa;
    /// Maximum represented length of each ordinary state. / 各普通状态表示的最大字符串长度。
    vector<I> len;
    /// Endpos occurrence counts; rebuild after ins(). / endpos 出现次数；ins() 后须重建。
    vector<I> siz;
    /// Suffix-terminal flags; rebuild after ins(). / 是否表示整串后缀；ins() 后须重建。
    vector<I> isend;
    /// pos[i] represents text[0..i]; no empty-prefix entry. / pos[i] 表示 text[0..i]，不含空前缀。
    vector<I> pos;
    /// Real-state transitions, NONE if absent; use next_state for ROOT. / 普通状态转移，缺失为 NONE；根请用 next_state。
    vector<array<int,26>> ch;
    /// Largest real-state ID, -1 when empty. / 普通状态最大编号，空自动机为 -1。
    I idx=-1;
    /// State representing the entire text; ROOT when empty. / 整串对应状态；空文本为 ROOT。
    I pre=ROOT;
private:
    array<int,26> root_ch;
    vector<I> endpoint;
    bool counts_ready=false;
    I new_state() {
        pa.push_back(ROOT);len.push_back(0);siz.push_back(0);isend.push_back(0);
        array<int,26> edges;edges.fill((int)NONE);ch.push_back(edges);endpoint.push_back(0);
        return (I)ch.size()-1;
    }
    int& edge(I state,int c) {return state==ROOT?root_ch[c]:ch[state][c];}
    void check_state(I state) const {if(state!=ROOT && (state<0 || state>idx))throw out_of_range("invalid SAM state");}
public:
    /// @brief Builds from lowercase text and aggregates occurrences in O(n).
    /// 中文：从小写文本构造自动机并汇总出现次数，O(n)。
    explicit SAM(const string& s="") {
        root_ch.fill((int)NONE);xk::str::check_lowercase(s);
        for(unsigned char c:s)ins(c-'a');build_counts();
    }
    /// @brief Longest represented string length; ROOT represents the empty string.
    /// 中文：返回状态表示的最长串长度；ROOT 表示空串。
    I state_length(I state) const {check_state(state);return state==ROOT?0:len[state];}
    /// @brief Suffix link, with ROOT linking to NONE.
    /// 中文：返回 suffix link；ROOT 的链接为 NONE。
    I suffix_link(I state) const {check_state(state);return state==ROOT?NONE:pa[state];}
    /// @brief Transition on encoded character 0..25, or NONE when absent.
    /// 中文：查询编码 0..25 的字符转移；不存在时返回 NONE。
    I next_state(I state,int c) const {
        check_state(state);if(c<0 || c>=26)throw invalid_argument("SAM character outside 0..25");
        return state==ROOT?root_ch[c]:ch[state][c];
    }
    /// @brief Prefix state by length; length 0 returns ROOT, otherwise pos[length-1].
    /// 中文：按前缀长度查询状态；长度 0 返回 ROOT，否则返回 pos[length-1]。
    I prefix_state(size_t length) const {
        if(length>pos.size())throw out_of_range("invalid prefix length");return length?pos[length-1]:ROOT;
    }
    /// @brief Appends an encoded character 0..25; grows storage and invalidates occurrence/terminal caches.
    /// 中文：追加编码 0..25 的字符，自动扩容，并使次数和后缀标记缓存失效。
    void ins(int c) {
        if(c<0 || c>=26)throw invalid_argument("SAM character outside 0..25");
        counts_ready=false;
        I p=pre,old_length=p==ROOT?0:len[p],np=new_state();pre=np;endpoint[np]=1;len[np]=old_length+1;
        while(p!=NONE && edge(p,c)==NONE){edge(p,c)=(int)np;p=p==ROOT?NONE:pa[p];}
        if(p==NONE)pa[np]=ROOT;
        else {
            I q=edge(p,c),plen=p==ROOT?0:len[p];
            if(len[q]==plen+1)pa[np]=q;
            else {
                I clone=new_state();len[clone]=plen+1;ch[clone]=ch[q];pa[clone]=pa[q];
                pa[q]=pa[np]=clone;
                while(p!=NONE && edge(p,c)==q){edge(p,c)=(int)clone;p=p==ROOT?NONE:pa[p];}
            }
        }
        idx=(I)ch.size()-1;pos.push_back(pre);
    }
    /// @brief Rebuilds endpos counts and suffix-terminal flags in O(n); safe to repeat.
    /// 中文：O(n) 重建 endpos 次数和后缀终止标记，可重复调用。
    void build_counts() {
        vector<I> count(pos.size()+1),order(ch.size());
        for(I length:len)++count[length];
        for(size_t i=1;i<count.size();++i)count[i]+=count[i-1];
        for(I v=idx;v>=0;--v)order[--count[len[v]]]=v;
        siz=endpoint;
        for(I i=idx;i>=0;--i){I v=order[i];if(pa[v]!=ROOT)siz[pa[v]]+=siz[v];}
        isend.assign(ch.size(),0);for(I v=pre;v!=ROOT;v=pa[v])isend[v]=1;
        counts_ready=true;
    }
    /// @brief Counts overlapping occurrences, rebuilding lazily; empty pattern occurs text length+1 times.
    /// 中文：统计允许重叠的出现次数，必要时重建；空模式出现 文本长+1 次。
    I occurrences(const string& pattern) {
        xk::str::check_lowercase(pattern);if(!counts_ready)build_counts();
        if(pattern.empty())return (I)pos.size()+1;
        I state=ROOT;
        for(unsigned char c:pattern){state=next_state(state,c-'a');if(state==NONE)return 0;}
        return siz[state];
    }
    /// @brief Suffix-link tree children for real states only; ROOT children are provided separately.
    /// 中文：返回普通状态的 suffix-link 树子节点；ROOT 的子节点由 root_children() 单独提供。
    vector<vector<I>> getpa() const {
        vector<vector<I>> tree(ch.size());for(I v=0;v<=idx;++v)if(pa[v]!=ROOT)tree[pa[v]].push_back(v);return tree;
    }
    /// @brief Children of virtual ROOT in the suffix-link tree, O(states).
    /// 中文：返回 suffix-link 树中虚根 ROOT 的子节点，O(状态数)。
    vector<I> root_children() const {
        vector<I> result;for(I v=0;v<=idx;++v)if(pa[v]==ROOT)result.push_back(v);return result;
    }
};
