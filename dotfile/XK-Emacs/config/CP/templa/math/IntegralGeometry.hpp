#pragma once
#include "Geometry2D.hpp"

/** @brief Compatibility aliases for integer geometry; predicates use i128 intermediates.
 * 中文：整数几何的兼容别名；几何判定使用 i128 中间量。
 * @details Coordinates must have absolute value <= 10^18. Infinite lines need distinct endpoints.
 * 中文：坐标绝对值要求不超过 10^18；无限直线必须由不同端点定义。 */
using Real = ld;
using R = ll;
using Point = xk::geo::IPoint;
using Line = xk::geo::Line<ll>;
using Segment = xk::geo::Segment<ll>;
using xk::geo::dot;
using xk::geo::cross;
using xk::geo::square;
using xk::geo::abs;
using xk::geo::distance;
using xk::geo::ccw;
using xk::geo::normalize;
using xk::geo::PolarLess;
using xk::geo::polar_sort;
using xk::geo::parallel;
using xk::geo::orthogonal;
using xk::geo::intersect;
