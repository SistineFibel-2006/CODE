#pragma once
#include "StringIndex.hpp"

/** @brief Lowercase multiset trie; root=-1, ordinary nodes=0..size-1, missing=NONE (-3).
 * 中文：小写字母多重集合字典树；根为 -1，普通节点从 0 开始，缺失为 NONE（-3）。
 * @details Supports duplicates and empty strings. Insert/find/count take O(string length); O(26*nodes) memory.
 * 中文：支持重复词和空串；插入/查找/计数为 O(串长)，空间 O(26*节点数)。 */
struct Trie {
    static constexpr int ROOT=xk::str::ROOT, NONE=xk::str::NONE;
    struct Node {
        /// Character transitions (0..25); NONE means absent. / 字符转移（0..25），NONE 表示缺失。
        array<int,26> next;
        /// Parent ID; ROOT's parent is NONE. / 父节点编号；根的父节点为 NONE。
        int parent=NONE;
        /// Number of inserted strings with this prefix. / 以本节点路径为前缀的插入串数量。
        ll pass=0;
        /// Number of inserted strings ending here. / 在本节点结束的完整字符串数量。
        ll terminal=0;
        Node() {next.fill(NONE);}
    };
private:
    Node root_node;
    vector<Node> nodes;
public:
    /// @brief Access a real node or ROOT safely; negative IDs are never vector indices.
    /// 中文：安全读取普通节点或 ROOT，负编号不会作为 vector 下标。
    const Node& node(int id) const {
        if(id==ROOT)return root_node;
        if(id<0 || id>=(int)nodes.size())throw out_of_range("invalid trie node");
        return nodes[id];
    }
    /// @brief Number of real nodes, excluding the virtual root.
    /// 中文：普通节点数，不包含虚根。
    int size() const {return (int)nodes.size();}
    /// @brief Adds one copy and returns its terminal node ID; empty string returns ROOT.
    /// 中文：插入一份字符串并返回末端节点编号；空串返回 ROOT。
    int insert(const string& s) {
        xk::str::check_lowercase(s);int u=ROOT;++root_node.pass;
        for(unsigned char c:s){
            int symbol=c-'a';int v=node(u).next[symbol];
            if(v==NONE){
                v=(int)nodes.size();nodes.emplace_back();nodes[v].parent=u;
                if(u==ROOT)root_node.next[symbol]=v;else nodes[u].next[symbol]=v;
            }
            u=v;++nodes[u].pass;
        }
        if(u==ROOT)++root_node.terminal;else ++nodes[u].terminal;
        return u;
    }
    /// @brief Finds the path endpoint, ROOT for empty text, or NONE if absent.
    /// 中文：查找路径末端；空串返回 ROOT，路径不存在返回 NONE。
    int find(const string& s) const {
        xk::str::check_lowercase(s);int u=ROOT;
        for(unsigned char c:s){u=node(u).next[c-'a'];if(u==NONE)return NONE;}
        return u;
    }
    /// @brief Number of copies of this exact word.
    /// 中文：返回该完整字符串的插入份数。
    ll count(const string& s) const {int u=find(s);return u==NONE?0:node(u).terminal;}
    /// @brief Number of inserted strings having this prefix; empty prefix counts all strings.
    /// 中文：返回以该串为前缀的插入字符串数；空前缀计入所有字符串。
    ll count_prefix(const string& s) const {int u=find(s);return u==NONE?0:node(u).pass;}
};
