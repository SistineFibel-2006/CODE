#pragma once
#include "Trie.hpp"

/** @brief Lowercase Aho-Corasick matcher; root=-1, node/pattern IDs start at 0.
 * 中文：小写字母 AC 自动机；根为 -1，普通节点和模式串编号均从 0 开始。
 * @details Build O(26*nodes); supports duplicate/empty patterns and rebuilding after insertion.
 * 中文：构建 O(26*节点数)；支持重复模式串、空模式串，以及追加模式后重建。 */
class AhoCorasick {
    Trie trie;
    vector<int> endpoints, lengths, order, dictionary;
    vector<vector<int>> output;
    vector<int> root_output;
    vector<array<int,26>> go;
    array<int,26> root_go;
    bool ready=false;
    int advance(int state,int c) const {return state==ROOT?root_go[c]:go[state][c];}
public:
    static constexpr int ROOT=xk::str::ROOT, NONE=xk::str::NONE;
    /// Failure links for real nodes, valid after build(); ROOT's failure is NONE via suffix_link().
    /// 中文：普通节点的失败链接，build() 后有效；ROOT 的失败链接通过 suffix_link() 返回 NONE。
    vector<int> failure;
    /// @brief Number of real nodes, excluding ROOT.
    /// 中文：返回普通节点数，不含 ROOT。
    int size() const {return trie.size();}
    /// @brief Reads a trie node, including the virtual ROOT.
    /// 中文：读取 trie 节点，支持虚根 ROOT。
    const Trie::Node& node(int id) const {return trie.node(id);}
    /// @brief Adds a pattern and returns its zero-based pattern ID; invalidates cached transitions.
    /// 中文：添加模式串并返回从 0 开始的模式编号，同时使转移缓存失效。
    int add_pattern(const string& pattern) {
        int end=trie.insert(pattern),id=(int)endpoints.size();
        endpoints.push_back(end);lengths.push_back((int)pattern.size());
        output.resize(size());
        if(end==ROOT)root_output.push_back(id);else output[end].push_back(id);
        ready=false;return id;
    }
    /// @brief Builds failure links and complete transitions without changing trie edges; safe to repeat.
    /// 中文：构建失败链接和完整转移，不修改 trie 原边，可重复调用。
    void build() {
        int n=size();failure.assign(n,ROOT);dictionary.assign(n,ROOT);go.resize(n);order.clear();
        for(int c=0;c<26;++c){int child=node(ROOT).next[c];root_go[c]=child==NONE?ROOT:child;if(child!=NONE)order.push_back(child);}
        for(size_t i=0;i<order.size();++i){
            int u=order[i],f=failure[u];
            dictionary[u]=(f!=ROOT && !output[f].empty())?f:(f==ROOT?ROOT:dictionary[f]);
            for(int c=0;c<26;++c){
                int child=node(u).next[c];
                if(child==NONE)go[u][c]=advance(f,c);
                else {go[u][c]=child;failure[child]=advance(f,c);order.push_back(child);}
            }
        }
        ready=true;
    }
    /// @brief Failure link for a node; ROOT maps to NONE. Builds lazily.
    /// 中文：返回节点失败链接；ROOT 对应 NONE，必要时自动构建。
    int suffix_link(int state) {node(state);if(!ready)build();return state==ROOT?NONE:failure[state];}
    /// @brief Consumes one lowercase character from ROOT or a real state; builds lazily.
    /// 中文：从 ROOT 或普通状态读入一个小写字符，必要时自动构建。
    int step(int state,char c) {node(state);int symbol=xk::str::lowercase_symbol((unsigned char)c);if(!ready)build();return advance(state,symbol);}
    /** @brief Overlapping counts in pattern-ID order; O(text length+nodes+patterns) after build.
     * 中文：按模式编号返回可重叠的出现次数；构建后 O(文本长+节点数+模式数)。
     * Empty patterns occur text.size()+1 times. Repeated queries do not accumulate counts.
     * 中文：空模式串出现 text.size()+1 次；重复查询不会累计次数。 */
    vector<ll> match_counts(const string& text) {
        xk::str::check_lowercase(text);if(!ready)build();vector<ll> hits(size()),result(endpoints.size());
        int state=ROOT;
        for(unsigned char c:text){state=advance(state,c-'a');if(state!=ROOT)++hits[state];}
        for(int i=(int)order.size()-1;i>=0;--i){int u=order[i];if(failure[u]!=ROOT)hits[failure[u]]+=hits[u];}
        for(size_t i=0;i<endpoints.size();++i)result[i]=endpoints[i]==ROOT?(ll)text.size()+1:hits[endpoints[i]];
        return result;
    }
    /** @brief Calls emit(start,pattern_id) for every match, including empty patterns; O(text+matches) after build.
     * 中文：对每个匹配调用 emit(起始位置,模式编号)，包括空模式；构建后 O(文本长+匹配数)。
     * Both positions and IDs are zero-based; callbacks must not modify the matcher while scanning.
     * 中文：位置和模式编号均从 0 开始；扫描期间回调不可修改自动机。 */
    template<class Emit> void find_all(const string& text,Emit emit) {
        xk::str::check_lowercase(text);if(!ready)build();int state=ROOT;
        for(int id:root_output)emit(0LL,id);
        for(ll i=0;i<(ll)text.size();++i){
            state=advance(state,text[i]-'a');
            for(int u=state;u!=ROOT;u=dictionary[u])for(int id:output[u])emit(i+1-lengths[id],id);
            for(int id:root_output)emit(i+1,id);
        }
    }
};
