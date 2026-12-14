#pragma once
#include "Geometry2D.hpp"
namespace xk::geo {
/** @brief Monotone-chain convex hull in CCW order, O(n log n); no repeated closing vertex.
 * 中文：单调链凸包，逆时针输出，复杂度 O(n log n)，不重复首尾顶点。
 * @details Duplicate points are removed. keep_collinear retains all boundary points; all-collinear output is sorted.
 * 中文：自动去重；keep_collinear 为真时保留边界共线点，全共线时按坐标排序输出。
 * Floating orientation uses EPS; prefer integer points for exact hull topology.
 * 中文：浮点方向判定使用 EPS；需要精确凸包结构时优先使用整数点。 */
template<class T>
vector<Point<T>> convex_hull(vector<Point<T>> points, bool keep_collinear=false) {
    sort(points.begin(),points.end());points.erase(unique(points.begin(),points.end()),points.end());
    if(points.size()<=2) return points;
    bool collinear=true;
    for(size_t i=1;i+1<points.size();++i) if(orientation(points.front(),points.back(),points[i])) {collinear=false;break;}
    if(collinear) {
        if(keep_collinear) return points;
        return {points.front(),points.back()};
    }
    auto build=[&](auto first,auto last){
        vector<Point<T>> chain;
        for(auto it=first;it!=last;++it){
            while(chain.size()>=2){
                int turn=orientation(chain[chain.size()-2],chain.back(),*it);
                if(turn>0 || (keep_collinear && turn==0))break;
                chain.pop_back();
            }
            chain.push_back(*it);
        }
        return chain;
    };
    auto lower=build(points.begin(),points.end()),upper=build(points.rbegin(),points.rend());
    lower.pop_back();upper.pop_back();lower.insert(lower.end(),upper.begin(),upper.end());return lower;
}
} // namespace xk::geo
