#pragma once
#include "SCC.hpp"

namespace xk {
/** @brief 2-SAT with zero-based variables, O(n+clauses); uses project-owned SCC.
 * 中文：变量从 0 开始的 2-SAT，O(n+子句数)，使用项目内 SCC 实现。 */
class TwoSAT {
    SCC graph;
    vector<bool> assignment;
    bool solved=false,possible=false;
public:
    explicit TwoSAT(int n):graph(2*n),assignment(n){}
    /// @brief Adds (x[i]==f) OR (x[j]==g). / 添加子句 (x[i]==f) 或 (x[j]==g)。
    void add_clause(int i,bool f,int j,bool g){
        assert(i>=0 && i<(int)assignment.size() && j>=0 && j<(int)assignment.size());
        graph.add_edge(2*i+!f,2*j+g);graph.add_edge(2*j+!g,2*i+f);solved=false;
    }
    /// @brief Determines satisfiability and stores one assignment; safe to repeat.
    /// 中文：判断是否有解并保存一组解，可重复调用。
    bool satisfiable(){
        graph.build();solved=true;possible=true;
        for(int i=0;i<(int)assignment.size();++i){if(graph.id[2*i]==graph.id[2*i+1])possible=false;assignment[i]=graph.id[2*i]<graph.id[2*i+1];}
        return possible;
    }
    /// @brief Read assignment after satisfiable() returned true. / 仅在 satisfiable() 返回 true 后读取解。
    const vector<bool>& answer()const{assert(solved && possible);return assignment;}
};
}
