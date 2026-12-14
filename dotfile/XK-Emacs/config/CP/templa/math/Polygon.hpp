#pragma once
#include "Geometry2D.hpp"
namespace xk::geo {
/** @brief Three-way point location result.
 * 中文：点的位置判定结果：外部、边界、内部。 */
enum class Location { Outside=-1, Boundary=0, Inside=1 };
/// @brief Signed doubled area, positive for CCW polygons; O(n).
/// 中文：有向面积的两倍，逆时针多边形为正；复杂度 O(n)。
template<class T> Wide<T> signed_area2(const vector<Point<T>>& polygon) {
    Wide<T> result=0;int n=(int)polygon.size();
    for(int i=0;i<n;++i)result+=cross(polygon[i],polygon[(i+1)%n]);
    return result;
}
/// @brief Unsigned polygon area as long double.
/// 中文：返回 long double 类型的多边形面积绝对值。
template<class T> long double polygon_area(const vector<Point<T>>& polygon) {return fabsl((long double)signed_area2(polygon))/2;}
/** @brief Point in a simple polygon by winding number, O(n); either orientation is accepted.
 * 中文：用绕数判断点在简单多边形中的位置，复杂度 O(n)，支持两种顶点方向。
 * @details Empty, singleton and segment inputs are supported; do not repeat the closing vertex.
 * 中文：支持空集、单点和线段输入；无需重复首尾顶点。 */
template<class T> Location point_in_polygon(const vector<Point<T>>& polygon,Point<T> p) {
    int winding=0,n=(int)polygon.size();
    for(int i=0;i<n;++i){
        auto a=polygon[i],b=polygon[(i+1)%n];
        if(intersect(Segment<T>{a,b},p))return Location::Boundary;
        int ay=sign(Wide<T>(a.y)-p.y),by=sign(Wide<T>(b.y)-p.y),turn=orientation(a,b,p);
        if(ay<=0 && by>0 && turn>0)++winding;
        if(by<=0 && ay>0 && turn<0)--winding;
    }
    return winding?Location::Inside:Location::Outside;
}
/** @brief Point in a strict CCW convex polygon in O(log n).
 * 中文：在严格逆时针凸多边形中判断点的位置，复杂度 O(log n)。
 * @details Use convex_hull(points,false); no duplicated vertices or consecutive collinear edges. Supports size 0/1/2.
 * 中文：建议传入 convex_hull(points,false)；无重复顶点和连续共线边，支持 0/1/2 个顶点。 */
template<class T> Location point_in_convex_polygon(const vector<Point<T>>& hull,Point<T> p) {
    int n=(int)hull.size();
    if(n==0)return Location::Outside;
    if(n==1)return intersect(Segment<T>{hull[0],hull[0]},p)?Location::Boundary:Location::Outside;
    if(n==2)return intersect(Segment<T>{hull[0],hull[1]},p)?Location::Boundary:Location::Outside;
    int left=orientation(hull[0],hull[1],p),right=orientation(hull[0],hull[n-1],p);
    if(left<0 || right>0)return Location::Outside;
    if(!left)return intersect(Segment<T>{hull[0],hull[1]},p)?Location::Boundary:Location::Outside;
    if(!right)return intersect(Segment<T>{hull[0],hull[n-1]},p)?Location::Boundary:Location::Outside;
    int l=1,r=n-1;
    while(r-l>1){int mid=(l+r)/2;if(orientation(hull[0],hull[mid],p)>=0)l=mid;else r=mid;}
    int turn=orientation(hull[l],hull[r],p);
    return turn<0?Location::Outside:(turn==0?Location::Boundary:Location::Inside);
}
} // namespace xk::geo
