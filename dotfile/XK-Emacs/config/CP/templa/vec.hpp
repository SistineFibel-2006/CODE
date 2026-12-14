#pragma once

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

template<class Elem> struct vec;

/**
 * @brief A mutable iterator range with common sequence algorithms.
 * 中文：可变迭代器区间，提供常见序列操作。
 * @details Obtain a view with v(), v(l,r), or v(i); indices and ranges are zero-based and half-open.
 * 中文：使用 v()、v(l,r) 或 v(i) 获取视图；下标从 0 开始，区间为左闭右开。
 */
template<class Iter>
struct seq_view {
    using Ref = typename std::iterator_traits<Iter>::reference;
    using Elem = typename std::iterator_traits<Iter>::value_type;

    Iter a, b;

    Iter begin() const { return a; }
    Iter end() const { return b; }
    int size() const { return static_cast<int>(b - a); }

    seq_view(Iter first, Iter last) : a(first), b(last) {}

    seq_view sort() const {
        std::sort(a, b);
        return *this;
    }

    template<class Compare>
    seq_view sort(Compare compare) const {
        std::sort(a, b, compare);
        return *this;
    }

    decltype(auto) operator[](int index) const { return *(a + index); }

    template<class Compare = std::less<Elem>, class Result = vec<int>>
    Result sorti(Compare compare = Compare{}) const {
        Result order(size());
        for (int i = 0; i < size(); ++i) order[i] = i;
        order().sort([&](int lhs, int rhs) { return compare(a[lhs], a[rhs]); });
        return order;
    }

    template<class Result = vec<Elem>>
    Result col() const {
        return Result(begin(), end());
    }

    template<class Equal = std::equal_to<Elem>, class Result = vec<std::pair<Elem, int>>>
    Result rle(Equal equal = Equal{}) const {
        Result result;
        for (const auto& value : *this) {
            if (result.empty() || !equal(result.back().first, value)) result.emp(value, 1);
            else ++result.back().second;
        }
        return result;
    }

    Iter uni() const { return std::unique(a, b); }
    Iter lb(const Elem& value) const { return std::lower_bound(a, b, value); }
    Iter ub(const Elem& value) const { return std::upper_bound(a, b, value); }
    int lbi(const Elem& value) const { return static_cast<int>(lb(value) - a); }
    int ubi(const Elem& value) const { return static_cast<int>(ub(value) - a); }
    seq_view bound(const Elem& left, const Elem& right) const { return {lb(left), lb(right)}; }

    template<class Compare>
    Iter lb(const Elem& value, Compare compare) const {
        return std::lower_bound(a, b, value, compare);
    }

    template<class Compare>
    Iter ub(const Elem& value, Compare compare) const {
        return std::upper_bound(a, b, value, compare);
    }

    template<class Predicate>
    Iter when_true_to_false(Predicate predicate) const {
        if (a == b) return a;
        return std::lower_bound(a, b, *a,
            [&](const Elem& value, const Elem&) { return predicate(value); });
    }

    seq_view same(const Elem& value) const { return {lb(value), ub(value)}; }

    template<class Function>
    auto map(Function function) const {
        using ResultElem = std::decay_t<std::invoke_result_t<Function, Ref>>;
        vec<ResultElem> result;
        for (const auto& value : *this) result.emp(function(value));
        return result;
    }

    Iter max() const { return std::max_element(a, b); }
    Iter min() const { return std::min_element(a, b); }

    template<class Compare>
    Iter min(Compare compare) const { return std::min_element(a, b, compare); }

    seq_view rev() const {
        std::reverse(a, b);
        return *this;
    }
};

/**
 * @brief Vector wrapper with chainable insertion and iterator-range helpers.
 * 中文：支持链式插入和迭代器区间操作的 vector 封装。
 * @details v() returns a mutable view; v(l,r) selects [l,r), and v(i) returns the iterator at index i.
 * 中文：v() 返回可变视图；v(l,r) 选取 [l,r)；v(i) 返回下标 i 对应的迭代器。
 */
template<class Elem>
struct vec {
    using Base = std::vector<Elem>;
    using size_type = typename Base::size_type;
    using Iter = typename Base::iterator;
    using CIter = typename Base::const_iterator;
    using Reference = typename Base::reference;
    using ConstReference = typename Base::const_reference;
    using View = seq_view<Iter>;
    using CView = seq_view<CIter>;

    vec() = default;
    explicit vec(int count, const Elem& value = Elem())
        : a(count > 0 ? static_cast<size_type>(count) : 0, value) {}

    template<class InputIter>
    vec(InputIter first, InputIter last) : a(first, last) {}

    vec(std::initializer_list<Elem> values) : a(std::move(values)) {}
    vec(Base values) : a(std::move(values)) {}

    /// @brief Borrow the underlying vector without copying; mutations affect this vec.
    /// 中文：零拷贝访问底层 vector，修改会同步作用于当前 vec。
    Base& as_vector() & { return a; }
    /// @brief Borrow the underlying vector read-only, without copying.
    /// 中文：零拷贝、只读访问底层 vector。
    const Base& as_vector() const & { return a; }
    /// @brief Move the vector out of an rvalue; the source remains valid but unspecified.
    /// 中文：从右值移出底层 vector；原对象仍有效，但内容未指定。
    Base as_vector() && { return std::move(a); }
    /// @brief Copy a const rvalue into an owning vector, avoiding a dangling reference.
    /// 中文：常量右值复制为独立 vector，避免返回悬空引用。
    Base as_vector() const && { return a; }

    /** @brief Convert an lvalue to vector<Elem>& without copying.
     * 中文：将左值零拷贝转换为 vector<Elem>&。
     * @details static_cast<vector<T>&>(v) mutates v; static_cast<vector<T>>(v) copies.
     * 中文：static_cast<vector<T>&>(v) 可原地修改 v；static_cast<vector<T>>(v) 创建副本。
     * Function template deduction does not use conversions; pass v.as_vector() instead.
     * 中文：函数模板参数推导不会使用转换运算符；此时请传入 v.as_vector()。 */
    operator Base&() & { return a; }
    /// @brief Read-only vector reference conversion. / 转换为只读 vector 引用。
    operator const Base&() const & { return a; }
    /// @brief Move-convert an rvalue to an owning vector. / 将右值移动转换为独立 vector。
    operator Base() && { return std::move(a); }
    /// @brief Copy-convert a const rvalue to an owning vector. / 将常量右值复制转换为独立 vector。
    operator Base() const && { return a; }

    Iter begin() { return a.begin(); }
    CIter begin() const { return a.begin(); }
    CIter cbegin() const { return a.cbegin(); }
    Iter end() { return a.end(); }
    CIter end() const { return a.end(); }
    CIter cend() const { return a.cend(); }
    int size() const { return static_cast<int>(a.size()); }
    bool empty() const { return a.empty(); }

    Reference back() { return a.back(); }
    ConstReference back() const { return a.back(); }

    vec sortunied() const {
        vec result = *this;
        result().sort();
        result.a.erase(result().uni(), result.end());
        return result;
    }

    Iter operator()(int index) { return a.begin() + index; }
    CIter operator()(int index) const { return a.begin() + index; }
    View operator()(int left, int right) { return {(*this)(left), (*this)(right)}; }
    CView operator()(int left, int right) const { return {(*this)(left), (*this)(right)}; }
    View operator()() { return (*this)(0, size()); }
    CView operator()() const { return (*this)(0, size()); }

    Reference operator[](int index) { return a[index]; }
    ConstReference operator[](int index) const { return a[index]; }
    Base& operator*() { return a; }
    const Base& operator*() const { return a; }

    void reserve(size_type count) { a.reserve(count); }
    void resize(size_type count) { a.resize(count); }
    void resize(size_type count, const Elem& value) { a.resize(count, value); }
    void clear() { a.clear(); }
    void assign(size_type count, const Elem& value) { a.assign(count, value); }

    template<class InputIter>
    void assign(InputIter first, InputIter last) { a.assign(first, last); }

    Iter erase(Iter position) { return a.erase(position); }
    Iter erase(Iter first, Iter last) { return a.erase(first, last); }

    vec& push(Elem value) {
        a.push_back(std::move(value));
        return *this;
    }

    template<class... Args>
    vec& emp(Args&&... args) {
        a.emplace_back(std::forward<Args>(args)...);
        return *this;
    }

    template<class Range>
    vec& app(const Range& values) {
        for (const auto& value : values) a.push_back(value);
        return *this;
    }

    Elem pop() {
        Elem value = std::move(a.back());
        a.pop_back();
        return value;
    }

    bool operator==(const vec& other) const { return a == other.a; }
    bool operator!=(const vec& other) const { return a != other.a; }
    bool operator<(const vec& other) const { return a < other.a; }
    bool operator<=(const vec& other) const { return a <= other.a; }
    bool operator>(const vec& other) const { return a > other.a; }
    bool operator>=(const vec& other) const { return a >= other.a; }

    vec<vec<Elem>> pile(int count) const { return vec<vec<Elem>>(count, *this); }

    template<class Predicate>
    vec& filter(Predicate predicate) {
        size_type write = 0;
        for (size_type read = 0; read < a.size(); ++read) {
            if (predicate(a[read])) std::swap(a[write++], a[read]);
        }
        a.resize(write);
        return *this;
    }

private:
    Base a;
};

template<class Stream, class A, class B>
Stream& operator>>(Stream& input, vec<std::pair<A, B>>& values) {
    for (auto& value : values) input >> value.first >> value.second;
    return input;
}

template<class Stream, class T>
Stream& operator>>(Stream& input, vec<T>& values) {
    for (auto& value : values) input >> value;
    return input;
}

template<class Stream, class T>
Stream& operator<<(Stream& output, const vec<T>& values) {
    for (int i = 0; i < values.size(); ++i) {
        if (i) output << ' ';
        output << values[i];
    }
    return output;
}

template<class Stream, class A, class B>
Stream& operator<<(Stream& output, const vec<std::pair<A, B>>& values) {
    for (int i = 0; i < values.size(); ++i) {
        if (i) output << ' ';
        output << '(' << values[i].first << ',' << values[i].second << ')';
    }
    return output;
}
