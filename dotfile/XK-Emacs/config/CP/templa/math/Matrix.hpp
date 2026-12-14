#pragma once
#include "../base.hpp"

/**
 * @brief Fixed-size and dynamic matrix types with multiplication, power, inverse, and determinant.
 * 中文：定长和动态矩阵类型，支持乘法、幂、求逆和行列式。
 * @details Use Matrix<T,N,M> for fixed dimensions and Matrix<T> for runtime dimensions; inverse/determinant need field arithmetic.
 * 中文：Matrix<T,N,M> 用于定长矩阵，Matrix<T> 用于运行期大小；求逆和行列式需要域上的运算。
 */
template<class T, size_t N = 0, size_t M = N>
struct Matrix{
    array<array<T, M>, N> a;
    Matrix(){
        for(auto& i : a) i.fill(T{});
    }
    Matrix(const array<array<T, M>, N>& a): a(a){}
    Matrix(const vector<vector<T>>& b) : Matrix() {
        assert(b.size() == N);
        for(size_t i = 0; i < N; ++i) {
            assert(b[i].size() == M);
            for(size_t j = 0; j < M; ++j) a[i][j] = b[i][j];
        }
    }
    /// @brief Returns the identity matrix; requires N == M.
    /// 中文：返回单位矩阵；要求 N == M。
    static Matrix e(){
        static_assert(N == M, "this matrix is not square.");
        Matrix a;
        for(size_t i = 0; i < N; i++) a[i][i] = T{1};
        return a;
    }
    auto& operator[](size_t i){ return a[i]; }
    auto& operator[](size_t i) const { return a[i]; }
    auto begin(){ return a.begin(); }
    auto begin() const { return a.begin(); }
    auto end(){ return a.end(); }
    auto end() const { return a.end(); }
    bool operator==(const Matrix& b) const { return a == b.a; }
    bool operator!=(const Matrix& b) const { return a != b.a; }
    Matrix& operator+=(const Matrix& b){
        for(size_t i = 0; i < N; i++) for(size_t j = 0; j < M; j++) a[i][j] += b[i][j];
        return *this;
    }
    Matrix operator+(const Matrix& b) const {
        return Matrix(*this) += b;
    }
    Matrix& operator-=(const Matrix& b){
        for(size_t i = 0; i < N; i++) for(size_t j = 0; j < M; j++) a[i][j] -= b[i][j];
        return *this;
    }
    Matrix operator-(const Matrix& b) const {
        return Matrix(*this) -= b;
    }
    template<size_t K> Matrix<T, N, K> operator*(const Matrix<T, M, K>& b) const {
        Matrix<T, N, K> c;
        for(size_t j = 0; j < M; j++) for(size_t i = 0; i < N; i++) for(size_t k = 0; k < K; k++) c[i][k] += a[i][j] * b[j][k];
        return c;
    }
    Matrix& operator*=(const Matrix<T, M, M>& b){
        return *this = *this * b;
    }
    /// @brief Returns this square matrix raised to nonnegative exponent r.
    /// 中文：返回当前方阵的 r 次幂；r 必须非负。
    Matrix pow(long long r) const {
        if(r == 0) return e();
        if(r < 0) { auto inverse = inv(); return inverse.pow(-(r + 1)) * inverse; }
        Matrix ans = e(), A = *this;
        while(1){
            if(r & 1) ans *= A;
            if(r == 1) return ans;
            A *= A;
            r >>= 1;
        }
    }
    /// @brief Returns the inverse matrix; requires a square, nonsingular matrix over a field.
    /// 中文：返回逆矩阵；要求矩阵为域上的非奇异方阵。
    Matrix inv() const {
        Matrix A = *this, B = e();
        for(size_t i = 0; i < N; i++){
            if(A[i][i] == 0) for(size_t j = i + 1; j < N; j++) if(A[j][i] != 0){
                swap(A[i], A[j]);
                swap(B[i], B[j]);
                break;
            }
            assert("this matrix is not regular." && A[i][i] != 0);
            const T x = T{1} / A[i][i];
            for(size_t k = i; k < N; k++) A[i][k] *= x;
            for(size_t k = 0; k < N; k++) B[i][k] *= x;
            for(size_t j = 0; j < N; j++) if(i != j){
                const T x = A[j][i];
                for(size_t k = i; k < N; k++) A[j][k] -= A[i][k] * x;
                for(size_t k = 0; k < N; k++) B[j][k] -= B[i][k] * x;
            }
        }
        return B;
    }
    /// @brief Returns the determinant by Gaussian elimination.
    /// 中文：通过高斯消元计算行列式。
    T det() const {
        static_assert(N == M, "this matrix is not square.");
        Matrix A = *this;
        T ans = 1;
        for(size_t i = 0; i < N; i++){
            if(A[i][i] == 0) for(size_t j = i + 1; j < N; j++) if(A[j][i] != 0){
                swap(A[i], A[j]);
                ans = -ans;
                break;
            }
            if(A[i][i] == 0) return 0;
            ans *= A[i][i];
            const T x = T{1} / A[i][i];
            for(size_t k = i; k < N; k++) A[i][k] *= x;
            for(size_t j = i + 1; j < N; j++){
                const T x = A[j][i];
                for(size_t k = i; k < N; k++) A[j][k] -= A[i][k] * x;
            }
        }
        return ans;
    }
};





template<class T>
struct Matrix<T, 0, 0>{
    size_t N, M;
    vector<T> a;
    Matrix(size_t N, size_t M): N(N), M(M), a(N * M){}
    Matrix(const vector<vector<T>>& b): Matrix(b.size(), b.empty() ? 0 : b[0].size()){
        for(size_t i = 0; i < N; ++i) {
            assert(b[i].size() == M);
            for(size_t j = 0; j < M; ++j) (*this)[i][j] = b[i][j];
        }
    }
    static Matrix e(size_t N){
        Matrix a(N, N);
        for(size_t i = 0; i < N; i++) a[i][i] = T{1};
        return a;
    }
    auto operator[](size_t i){ return a.begin() + i * M; }
    auto operator[](size_t i) const { return a.begin() + i * M; }
    bool operator==(const Matrix& b) const { return N == b.N && M == b.M && a == b.a; }
    bool operator!=(const Matrix& b) const { return !(*this == b); }
    Matrix& operator+=(const Matrix& b){
        assert(N == b.N && M == b.M);
        for(size_t i = 0; i < N * M; i++) a[i] += b[i];
        return *this;
    }
    Matrix operator+(const Matrix& b) const {
        return Matrix(*this) += b;
    }
    Matrix& operator-=(const Matrix& b){
        assert(N == b.N && M == b.M);
        for(size_t i = 0; i < N * M; i++) a[i] -= b[i];
        return *this;
    }
    Matrix operator-(const Matrix& b) const {
        return Matrix(*this) -= b;
    }
    Matrix operator*(const Matrix& b) const {
        assert(M == b.N);
        const size_t K = b.M;
        Matrix c(N, K);
        for(size_t j = 0; j < M; j++) for(size_t i = 0; i < N; i++) for(size_t k = 0; k < K; k++) c[i][k] += (*this)[i][j] * b[j][k];
        return c;
    }
    Matrix& operator*=(const Matrix& b){
        return *this = *this * b;
    }
    Matrix pow(long long r) const {
        assert(N == M);
        if(r == 0) return e(N);
        if(r < 0) { auto inverse = inv(); return inverse.pow(-(r + 1)) * inverse; }
        Matrix ans = e(N), A = *this;
        while(1){
            if(r & 1) ans *= A;
            if(r == 1) return ans;
            A *= A;
            r >>= 1;
        }
    }
    Matrix inv() const {
        assert(N == M);
        Matrix A = *this, B = e(N);
        for(size_t i = 0; i < N; i++){
            if(A[i][i] == 0) for(size_t j = i + 1; j < N; j++) if(A[j][i] != 0){
                for(size_t k = i; k < N; k++) swap(A[i][k], A[j][k]);
                for(size_t k = 0; k < N; k++) swap(B[i][k], B[j][k]);
                break;
            }
            assert("this matrix is not regular." && A[i][i] != 0);
            const T x = T{1} / A[i][i];
            for(size_t k = i; k < N; k++) A[i][k] *= x;
            for(size_t k = 0; k < N; k++) B[i][k] *= x;
            for(size_t j = 0; j < N; j++) if(i != j){
                const T x = A[j][i];
                for(size_t k = i; k < N; k++) A[j][k] -= A[i][k] * x;
                for(size_t k = 0; k < N; k++) B[j][k] -= B[i][k] * x;
            }
        }
        return B;
    }
    T det() const {
        assert(N == M);
        Matrix A = *this;
        T ans = 1;
        for(size_t i = 0; i < N; i++){
            if(A[i][i] == 0) for(size_t j = i + 1; j < N; j++) if(A[j][i] != 0){
                for(size_t k = i; k < N; k++) swap(A[i][k], A[j][k]);
                ans = -ans;
                break;
            }
            if(A[i][i] == 0) return 0;
            ans *= A[i][i];
            const T x = T{1} / A[i][i];
            for(size_t k = i; k < N; k++) A[i][k] *= x;
            for(size_t j = i + 1; j < N; j++){
                const T x = A[j][i];
                for(size_t k = i; k < N; k++) A[j][k] -= A[i][k] * x;
            }
        }
        return ans;
    }
};

/// @brief Runtime-sized matrix alias. / 中文：运行期大小矩阵的别名。
template<class T> using DynamicMatrix = Matrix<T>;
/// @brief Fixed-size matrix alias; dimensions must be positive. / 中文：定长矩阵别名，维度须为正数。
template<class T, size_t N, size_t M=N> using StaticMatrix = Matrix<T,N,M>;
