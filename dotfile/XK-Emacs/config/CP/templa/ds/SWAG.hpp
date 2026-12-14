#pragma once
#include "../base.hpp"

/**
 * @brief Sliding Window Aggregation queue for associative operations.
 * 中文：支持结合运算的滑动窗口聚合队列。
 * @details Construct with op and identity; push, pop, and get are amortized O(1).
 * 中文：用运算 op 和单位元构造；push、pop、get 的摊还复杂度为 O(1)。
 */
/**
 * @brief Sliding Window Aggregation queue for any associative operation.
 * 中文：支持任意结合运算的滑动窗口聚合队列。
 * @tparam T value and aggregate type.
 * 中文：T 是元素类型和聚合结果类型。
 * @tparam Op callable with signature T(T, T); it must be associative.
 * 中文：Op 的调用形式为 T(T, T)，且必须满足结合律。
 * @details Construct with the operation and its identity. push adds at the
 * 中文：使用运算和单位元构造。push 将元素添加到队列
 * right, pop removes the leftmost item, and get returns the aggregate.
 * 中文：末尾；pop 删除最左侧元素；get 返回队列聚合值。
 * Example: SWAG<long long, decltype(op)> q(op, 0);
 * 中文：示例：SWAG<long long, decltype(op)> q(op, 0);
 */
template<class T, class Op>
struct SWAG{
    Op op;
    const T identity;
    ll size = 0;
    vector<T> fold_l, r;
    T fold_r;
    SWAG(Op operation, T identity): op(move(operation)), identity(move(identity)), fold_r(this->identity) {}
    /// @brief Returns the aggregate of all queued elements, or the identity if empty.
    /// 中文：返回队列中所有元素的聚合值；队列为空时返回单位元。
    T get() const {
        if(r.empty()){
            if(fold_l.empty()) return identity;
            return fold_l.back();
        }
        if(fold_l.empty()) return fold_r;
        return op(fold_l.back(), fold_r);
    }
    /// @brief Appends an element to the right side of the queue.
    /// 中文：将元素添加到队列右侧。
    void push(T a){
        if(r.empty()) fold_r = a;
        else fold_r = op(fold_r, a);
        r.push_back(a);
        size++;
    }
    /// @brief Removes the leftmost element. Requires the queue to be nonempty.
    /// 中文：删除队列最左侧元素；队列必须非空。
    void pop(){
        if(fold_l.empty()){
            for(ll i = size; i--; ) fold_l.push_back(r[i]);
            r.clear();
            for(ll i = 1; i < size; i++) fold_l[i] = op(fold_l[i], fold_l[i - 1]);
        }
        fold_l.pop_back();
        size--;
    }
};
