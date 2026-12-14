#pragma once
#include "../base.hpp"

/**
 * @brief Arithmetic and geometry helpers for pair-based 2D points.
 * 中文：基于 pair 表示的二维点的算术与几何工具。
 * @details Defines P<T>, vector arithmetic, dot/cross, rotation, and normalization; compatible with Geometry2D.hpp.
 * 中文：定义 P<T>、向量运算、点积与叉积、旋转和归一化；可与 Geometry2D.hpp 同时包含。
 */
template<class T> using P = pair<T, T>;
template<class T> P<T> operator+(const P<T>& a, const P<T>& b) { return {a.first + b.first, a.second + b.second}; }
template<class T> P<T> operator-(const P<T>& a, const P<T>& b) { return {a.first - b.first, a.second - b.second}; }
template<class T> P<T> operator-(const P<T>& a) { return {-a.first, -a.second}; }
template<class T, class U> P<T> operator*(const P<T>& a, const U& b) { return {a.first * b, a.second * b}; }
template<class T, class U> P<T> operator/(const P<T>& a, const U& b) { return {a.first / b, a.second / b}; }
template<class T> P<T>& operator+=(P<T>& a, const P<T>& b) { return a = a + b; }
template<class T> P<T>& operator-=(P<T>& a, const P<T>& b) { return a = a - b; }
template<class T, class U> P<T>& operator*=(P<T>& a, const U& b) { return a = a * b; }
template<class T, class U> P<T>& operator/=(P<T>& a, const U& b) { return a = a / b; }
template<class T> P<T> rotate(const P<T>& a) { return {-a.second, a.first}; } // 90 degree ccw
template<class T> T dot(const P<T>& a, const P<T>& b) { return a.first * b.first + a.second * b.second; }
template<class T> T cross(const P<T>& a, const P<T>& b) { return dot(rotate(a), b); }
template<class T> T square(const P<T>& a) { return dot(a, a); }
template<class T> ld abs(const P<T>& a) { return hypotl(a.first, a.second); }
template<class T> T gcd(const P<T>& a) { return gcd(a.first, a.second); }
template<class T> P<T> normalize(P<T> a) {
    if(a == P<T>{}) return a;
    a /= gcd(a);
    if(a < P<T>{}) a = -a;
    return a;
}
