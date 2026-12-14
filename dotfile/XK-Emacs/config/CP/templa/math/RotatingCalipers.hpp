#pragma once
#include "ConvexHull.hpp"
namespace xk::geo {
/** @brief A farthest pair of hull indices and their squared distance; empty input returns indices -1.
 * 中文：凸包最远点对的下标及距离平方；空输入时下标为 -1。 */
template<class T> struct DiameterResult {int first=-1,second=-1;Wide<T> squared_distance=0;};
/** @brief Diameter of a strict CCW convex hull in O(n); supports empty/singleton/two-point input.
 * 中文：在线性时间内计算严格逆时针凸包的直径，支持空集、单点及两点。
 * @details Pass convex_hull(points,false); indices refer to that hull, not the original point list.
 * 中文：传入 convex_hull(points,false)；结果下标指向凸包数组，不是原点集。 */
template<class T> DiameterResult<T> convex_diameter(const vector<Point<T>>& hull) {
    int n=(int)hull.size();DiameterResult<T> result;
    if(!n)return result;
    result.first=result.second=0;
    auto consider=[&](int a,int b){auto d=distance2(hull[a],hull[b]);if(d>result.squared_distance){result={a,b,d};}};
    if(n<=2){consider(0,n-1);return result;}
    int j=1;
    for(int i=0;i<n;++i){
        int next=(i+1)%n;
        auto height=[&](int k){return cross(hull[i],hull[next],hull[k]);};
        while(sign(height((j+1)%n)-height(j))>0)j=(j+1)%n;
        consider(i,j);consider(next,j);
        if(sign(height((j+1)%n)-height(j))==0){consider(i,(j+1)%n);consider(next,(j+1)%n);}
    }
    return result;
}
} // namespace xk::geo
