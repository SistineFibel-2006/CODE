#pragma once
#include "Geometry2D.hpp"

/** @brief Insertion-only integer convex hull, initially empty; maintains strict lower/upper chains.
 * 中文：仅支持插入的整数动态凸包，初始为空，维护去除边界共线中间点的上下凸链。
 * @details Coordinates have absolute value <= 10^18. Total O(n log n) over n insertions.
 * 中文：坐标绝对值要求不超过 10^18；n 次插入的总复杂度 O(n log n)。 */
struct Polygon {
    map<ll,ll> lower,upper;
    /// @brief Number of distinct hull vertices; empty/singleton hulls return 0/1.
    /// 中文：返回凸包不同顶点数；空凸包和单点凸包分别返回 0、1。
    ll size() const {
        if(lower.empty())return 0;
        ll result=(ll)lower.size()+(ll)upper.size();
        bool same_first=*lower.begin()==*upper.begin();
        bool same_last=*lower.rbegin()==*upper.rbegin();
        if(same_first)--result;
        if(same_last && !(same_first && lower.size()==1 && upper.size()==1))--result;
        return result;
    }
    /// @brief Inserts (x,y); duplicate and interior points do not increase the hull size.
    /// 中文：插入 (x,y)；重复点和内部点不会增加凸包顶点数。
    void add(ll x,ll y) {
        auto update=[&](map<ll,ll>& chain,bool is_lower){
            auto [p,inserted]=chain.try_emplace(x,y);
            if(!inserted)p->second=is_lower?min(p->second,y):max(p->second,y);
            auto bad=[&](auto it){
                if(it==chain.begin() || next(it)==chain.end())return false;
                auto a=prev(it),b=next(it);
                i128 turn=(i128(it->first)-a->first)*(i128(b->second)-a->second)
                         -(i128(it->second)-a->second)*(i128(b->first)-a->first);
                return is_lower?turn<=0:turn>=0;
            };
            if(bad(p)){chain.erase(p);return;}
            while(p!=chain.begin() && bad(prev(p)))chain.erase(prev(p));
            while(next(p)!=chain.end() && bad(next(p)))chain.erase(next(p));
        };
        update(lower,true);update(upper,false);
    }
};
