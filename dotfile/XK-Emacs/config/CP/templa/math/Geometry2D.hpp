#pragma once
#include "../base.hpp"
#include <optional>
#include "2DPairOperators.hpp"

namespace xk::geo {
inline constexpr long double EPS = 1e-12L;
/** @brief Integer predicates use signed 128-bit arithmetic; floating predicates use absolute EPS.
 * 中文：整数判定使用有符号 128 位中间量；浮点判定使用绝对误差 EPS。
 * @details Integer input coordinates should satisfy |coordinate| <= 10^18; accumulated sums must also fit i128.
 * 中文：整数输入坐标要求绝对值不超过 10^18；累加结果也必须能由 i128 表示。 */
template<class T> using Wide = conditional_t<is_integral_v<T>, i128, long double>;
template<class T> int sign(T value) {
    if constexpr (is_floating_point_v<T>) return (value>EPS)-(value<-EPS);
    else return (value>0)-(value<0);
}
/** @brief 2D point/vector. Ordering and equality are exact, including floating-point sorting.
 * 中文：二维点/向量；排序和相等比较均采用精确比较，包括浮点坐标。 */
template<class T=long double> struct Point {
    T x{}, y{};
    Point() = default;
    Point(T x, T y) : x(x), y(y) {}
    Point(pair<T,T> p) : x(p.first), y(p.second) {}
    operator pair<T,T>() const { return {x,y}; }
    Point operator+(Point b) const { return {x+b.x,y+b.y}; }
    Point operator-(Point b) const { return {x-b.x,y-b.y}; }
    Point operator-() const { return {-x,-y}; }
    Point operator*(T k) const { return {x*k,y*k}; }
    Point operator/(T k) const { return {x/k,y/k}; }
    Point& operator+=(Point b) { return *this=*this+b; }
    Point& operator-=(Point b) { return *this=*this-b; }
    Point& operator*=(T k) { return *this=*this*k; }
    Point& operator/=(T k) { return *this=*this/k; }
    bool operator==(Point b) const { return x==b.x && y==b.y; }
    bool operator!=(Point b) const { return !(*this==b); }
    bool operator<(Point b) const { return x<b.x || (x==b.x && y<b.y); }
    bool operator>(Point b) const { return b<*this; }
    Point rotate() const { return {-y,x}; }
    T gcd() const { return std::gcd(x,y); }
    friend istream& operator>>(istream& in, Point& p) { return in>>p.x>>p.y; }
    friend ostream& operator<<(ostream& out, const Point& p) { return out<<p.x<<' '<<p.y; }
};
using IPoint = Point<ll>;
using FPoint = Point<long double>;
/// @brief Dot product with widened intermediate arithmetic.
/// 中文：使用宽类型中间量计算点积。
template<class T> Wide<T> dot(Point<T> a, Point<T> b) { return Wide<T>(a.x)*b.x+Wide<T>(a.y)*b.y; }
/// @brief Cross product with widened intermediate arithmetic.
/// 中文：使用宽类型中间量计算叉积。
template<class T> Wide<T> cross(Point<T> a, Point<T> b) { return Wide<T>(a.x)*b.y-Wide<T>(a.y)*b.x; }
/// @brief Signed doubled triangle area; casts before coordinate subtraction.
/// 中文：有向三角形面积的两倍，在坐标相减前转换到宽类型。
template<class T> Wide<T> cross(Point<T> a, Point<T> b, Point<T> c) {
    return (Wide<T>(b.x)-a.x)*(Wide<T>(c.y)-a.y)-(Wide<T>(b.y)-a.y)*(Wide<T>(c.x)-a.x);
}
template<class T> Wide<T> square(Point<T> p) { return dot(p,p); }

/** @brief Polar-angle comparator around origin: counterclockwise from +x, then nearer first.
 * 中文：绕 origin 的极角比较器：从正 x 轴起逆时针排序，同方向按距离从近到远。
 * @details Points equal to origin come first; equal points compare equivalent. No EPS is used.
 * 中文：与 origin 重合的点放在最前，相同点视为等价；排序中不使用 EPS。
 * Integer coordinates (including origin) must have magnitude <= 1e18; i128 predicates are exact.
 * 中文：整数点及中心坐标绝对值须不超过 1e18，使用 i128 精确比较。
 * Floating coordinates and differences must be finite. atan2l supplies a transitive angle key;
 * equal computed angles are ordered by hypotl distance, then coordinates. Very close angles may round equal.
 * 中文：浮点坐标及差值须有限；用 atan2l 构造可传递的角度键，计算角度相同则按 hypotl 距离及坐标排序；极近角度可能舍入为相同值。
 * Example: sort(a.begin(),a.end(),PolarLess<ll>{origin}); also accepts pair<T,T> points.
 * 中文：示例：sort(a.begin(),a.end(),PolarLess<ll>{origin})；也支持 pair<T,T> 点。 */
template<class T> struct PolarLess {
    Point<T> origin{};
    bool operator()(Point<T> a, Point<T> b) const {
        Wide<T> ax=Wide<T>(a.x)-origin.x, ay=Wide<T>(a.y)-origin.y;
        Wide<T> bx=Wide<T>(b.x)-origin.x, by=Wide<T>(b.y)-origin.y;
        if constexpr (is_floating_point_v<T>)
            assert(isfinite(ax) && isfinite(ay) && isfinite(bx) && isfinite(by));
        bool az=ax==0 && ay==0, bz=bx==0 && by==0;
        if(az || bz) return az && !bz;
        int ah=(ay<0 || (ay==0 && ax<0)), bh=(by<0 || (by==0 && bx<0));
        if(ah!=bh) return ah<bh;
        if constexpr (is_integral_v<T>) {
            auto turn=ax*by-ay*bx;
            if(turn!=0) return turn>0;
            return ax*ax+ay*ay < bx*bx+by*by;
        } else {
            long double aa=atan2l(ay,ax), ba=atan2l(by,bx);
            // Normalize signed zero so the negative x axis always has angle +pi.
            // 中文：统一带符号零，负 x 轴的角度始终为 +pi。
            if(ay==0 && ax<0) aa=acosl(-1.0L);
            if(by==0 && bx<0) ba=acosl(-1.0L);
            if(aa!=ba) return aa<ba;
            long double ad=hypotl(ax,ay), bd=hypotl(bx,by);
            if(ad!=bd) return ad<bd;
            return a<b;
        }
    }
};

/** @brief Sorts points in place by PolarLess<T>, O(n log n); origin defaults to (0,0).
 * 中文：使用 PolarLess<T> 原地极角排序，O(n log n)，默认中心为 (0,0)。
 * @details Zero-based containers; zero vectors first, then CCW angles in [0,2pi), nearer first on a ray.
 * 中文：容器下标从 0 开始；零向量在前，其余按 [0,2pi) 逆时针排序，同射线按距离升序。 */
template<class T> void polar_sort(vector<Point<T>>& points, Point<T> origin={}) {
    sort(points.begin(),points.end(),PolarLess<T>{origin});
}
/// @brief Pair-point overload with the same polar order. / pair 点的极角排序重载，排序约定相同。
template<class T> void polar_sort(vector<pair<T,T>>& points, pair<T,T> origin={}) {
    sort(points.begin(),points.end(),PolarLess<T>{Point<T>(origin)});
}
/// @brief In-place polar sort for vec/V points; no vector copy. / vec/V 点的原地极角排序，不复制容器。
template<class T> void polar_sort(vec<Point<T>>& points, Point<T> origin={}) {
    polar_sort(points.as_vector(), origin);
}
/// @brief In-place polar sort for vec/V pair points. / vec/V 中 pair 点的原地极角排序。
template<class T> void polar_sort(vec<pair<T,T>>& points, pair<T,T> origin={}) {
    polar_sort(points.as_vector(), origin);
}

template<class T> Wide<T> distance2(Point<T> a, Point<T> b) {
    Wide<T> dx=Wide<T>(a.x)-b.x, dy=Wide<T>(a.y)-b.y; return dx*dx+dy*dy;
}
template<class T> long double abs(Point<T> p) { return hypotl((long double)p.x,(long double)p.y); }
template<class T> long double distance(Point<T> a, Point<T> b) { return sqrtl((long double)distance2(a,b)); }
/// @brief Orientation: +1 counterclockwise, -1 clockwise, 0 collinear.
/// 中文：方向判定：逆时针 +1，顺时针 -1，共线 0。
template<class T> int orientation(Point<T> a, Point<T> b, Point<T> c) { return sign(cross(a,b,c)); }
/** @brief Legacy five-way ccw: +1/-1 turns, +2 behind a, -2 beyond b, 0 on segment.
 * 中文：兼容五值 ccw：+1/-1 表示转向，+2 在 a 后方，-2 超出 b，0 在线段上。 */
template<class T> int ccw(Point<T> a, Point<T> b, Point<T> c) {
    int turn=orientation(a,b,c); if(turn) return turn;
    Wide<T> bx=Wide<T>(b.x)-a.x, by=Wide<T>(b.y)-a.y;
    Wide<T> cx=Wide<T>(c.x)-a.x, cy=Wide<T>(c.y)-a.y;
    if(sign(bx*cx+by*cy)<0) return 2;
    if(sign(cx*cx+cy*cy-bx*bx-by*by)>0) return -2;
    return 0;
}
/// @brief Integer direction normalization; zero remains zero and the first nonzero coordinate is positive.
/// 中文：整数方向归一化；零向量保持为零，第一个非零坐标取正。
template<class T> Point<T> normalize(Point<T> p) {
    static_assert(is_integral_v<T>);
    if(p==Point<T>{}) return p;
    p/=std::gcd(p.x,p.y); if(p<Point<T>{}) p=-p; return p;
}
/** @brief Infinite line through distinct points a,b.
 * 中文：经过不同两点 a、b 的无限直线。 */
template<class T=long double> struct Line { Point<T> a,b; };
/** @brief Closed segment; identical endpoints are allowed.
 * 中文：闭线段，允许两个端点重合。 */
template<class T=long double> struct Segment { Point<T> a,b; };
template<class T> bool parallel(const Line<T>& a,const Line<T>& b) { return sign(cross(a.b-a.a,b.b-b.a))==0; }
template<class T> bool orthogonal(const Line<T>& a,const Line<T>& b) { return sign(dot(a.b-a.a,b.b-b.a))==0; }
template<class T> bool intersect(const Line<T>& l,Point<T> p) { return orientation(l.a,l.b,p)==0; }
template<class T> bool intersect(const Line<T>& a,const Line<T>& b) { return !parallel(a,b) || intersect(a,b.a); }
/// @brief Tests membership in a closed segment, including a point segment.
/// 中文：判断点是否在闭线段上，支持退化为一个点的线段。
template<class T> bool intersect(const Segment<T>& s,Point<T> p) {
    if(orientation(s.a,s.b,p)) return false;
    return sign((Wide<T>(p.x)-s.a.x)*(Wide<T>(p.x)-s.b.x)+(Wide<T>(p.y)-s.a.y)*(Wide<T>(p.y)-s.b.y))<=0;
}
/// @brief Tests intersection of an infinite line and a closed segment.
/// 中文：判断无限直线与闭线段是否相交。
template<class T> bool intersect(const Line<T>& l,const Segment<T>& s) {
    return orientation(l.a,l.b,s.a)*orientation(l.a,l.b,s.b)<=0;
}
/// @brief Tests closed-segment intersection, including overlap and degenerate endpoints.
/// 中文：判断闭线段相交，支持重叠及退化端点。
template<class T> bool intersect(const Segment<T>& a,const Segment<T>& b) {
    int x=orientation(a.a,a.b,b.a),y=orientation(a.a,a.b,b.b);
    int z=orientation(b.a,b.b,a.a),w=orientation(b.a,b.b,a.b);
    if(!x && intersect(a,b.a)) return true;
    if(!y && intersect(a,b.b)) return true;
    if(!z && intersect(b,a.a)) return true;
    if(!w && intersect(b,a.b)) return true;
    return x*y<0 && z*w<0;
}
template<class T> FPoint to_float(Point<T> p) { return {(long double)p.x,(long double)p.y}; }
/// @brief Unique line intersection; parallel or coincident lines return nullopt.
/// 中文：求两直线的唯一交点；平行或重合返回 nullopt。
template<class T> optional<FPoint> line_intersection(const Line<T>& a,const Line<T>& b) {
    if(parallel(a,b)) return nullopt;
    FPoint p=to_float(a.a),d=to_float(a.b)-p,q=to_float(b.a),e=to_float(b.b)-q;
    return p+d*(cross(q-p,e)/cross(d,e));
}
/// @brief Orthogonal projection onto a nondegenerate line.
/// 中文：求点在非退化直线上的垂足。
template<class T> FPoint projection(const Line<T>& l,Point<T> p) {
    FPoint a=to_float(l.a),d=to_float(l.b)-a; assert(square(d)>0);
    return a+d*(dot(to_float(p)-a,d)/square(d));
}
/// @brief Shortest distance from a point to a closed segment.
/// 中文：求点到闭线段的最短距离。
template<class T> long double distance(const Segment<T>& s,Point<T> p) {
    FPoint a=to_float(s.a),d=to_float(s.b)-a,q=to_float(p);
    if(square(d)==0) return distance(a,q);
    long double t=clamp(dot(q-a,d)/square(d),0.0L,1.0L); return distance(a+d*t,q);
}
/// @brief Shortest distance between two closed segments.
/// 中文：求两条闭线段的最短距离。
template<class T> long double distance(const Segment<T>& a,const Segment<T>& b) {
    if(intersect(a,b)) return 0;
    return min({distance(a,b.a),distance(a,b.b),distance(b,a.a),distance(b,a.b)});
}
} // namespace xk::geo
