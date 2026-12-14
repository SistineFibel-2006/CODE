#pragma once
#include "../base.hpp"
#include <stdexcept>

namespace xk {
/** @brief Unsigned first-kind Stirling numbers c(i,k), i<=n; O(n^2) time/space, no division.
 * 中文：无符号第一类斯特林数 c(i,k)，i<=n；O(n^2) 时间和空间，不使用除法。 */
template<class Mint> vector<vector<Mint>> stirling_first(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<vector<Mint>> s(n+1);s[0]={Mint(1)};
    for(int i=1;i<=n;++i){s[i].resize(i+1);for(int k=1;k<=i;++k)s[i][k]=s[i-1][k-1]+(k<i?Mint(i-1)*s[i-1][k]:Mint(0));}return s;
}
/** @brief Second-kind Stirling numbers S(i,k), i<=n; O(n^2) time/space, arbitrary modulus.
 * 中文：第二类斯特林数 S(i,k)，i<=n；O(n^2) 时间和空间，支持任意模数。 */
template<class Mint> vector<vector<Mint>> stirling_second(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<vector<Mint>> s(n+1);s[0]={Mint(1)};
    for(int i=1;i<=n;++i){s[i].resize(i+1);for(int k=1;k<=i;++k)s[i][k]=s[i-1][k-1]+(k<i?Mint(k)*s[i-1][k]:Mint(0));}return s;
}
/** @brief Bell numbers B[0..n] via Bell triangle; O(n^2) time, O(n) space, arbitrary modulus.
 * 中文：通过贝尔三角求 B[0..n]，O(n^2) 时间、O(n) 空间，支持任意模数。 */
template<class Mint> vector<Mint> bell_numbers(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> result(n+1),row{Mint(1)};result[0]=1;
    for(int i=1;i<=n;++i){vector<Mint> next(i+1);next[0]=row.back();for(int j=1;j<=i;++j)next[j]=next[j-1]+row[j-1];result[i]=next[0];row=std::move(next);}return result;
}
/// @brief Derangements D[0..n], O(n), with D[0]=1 and D[1]=0; arbitrary modulus.
/// 中文：错排数 D[0..n]，O(n)，D[0]=1、D[1]=0；支持任意模数。
template<class Mint> vector<Mint> derangements(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> d(n+1);d[0]=1;
    for(int i=2;i<=n;++i)d[i]=Mint(i-1)*(d[i-1]+d[i-2]);return d;
}
/** @brief Catalan numbers C[0..n] by convolution recurrence, O(n^2), no division.
 * 中文：用卷积递推求卡特兰数 C[0..n]，O(n^2)，无除法，支持任意模数。 */
template<class Mint> vector<Mint> catalan_numbers(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> c(n+1);c[0]=1;
    for(int i=1;i<=n;++i)for(int j=0;j<i;++j)c[i]+=c[j]*c[i-1-j];return c;
}
/** @brief Eulerian row A(n,k), k descents, size n+1; O(n^2) time, O(n) space.
 * 中文：欧拉数第 n 行 A(n,k)，k 表示下降位置个数，长度 n+1；O(n^2) 时间、O(n) 空间。
 * @details A(0,0)=1, A(n,n)=0 for n>0; arbitrary modulus.
 * 中文：A(0,0)=1，n>0 时 A(n,n)=0，支持任意模数。 */
template<class Mint> vector<Mint> eulerian_row(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> a(n+1);a[0]=1;
    for(int i=1;i<=n;++i)for(int k=i;k>=0;--k)a[k]=Mint(k+1)*a[k]+(k?Mint(i-k)*a[k-1]:Mint(0));return a;
}
/** @brief Integer partition numbers p[0..n] by pentagonal recurrence, O(n sqrt(n)), arbitrary modulus.
 * 中文：广义五边形数递推求整数拆分数 p[0..n]，O(n sqrt(n))，支持任意模数。 */
template<class Mint> vector<Mint> partition_numbers(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> p(n+1);p[0]=1;
    for(int i=1;i<=n;++i)for(ll k=1;k*(3*k-1)/2<=i;++k){
        ll a=k*(3*k-1)/2,b=k*(3*k+1)/2;Mint term=p[i-a];if(b<=i)term+=p[i-b];
        if(k&1)p[i]+=term;else p[i]-=term;
    }return p;
}
/** @brief Ordered Bell/Fubini numbers sum(k!*S(n,k)); O(n^2) time, O(n) space.
 * 中文：有序贝尔数 sum(k!*S(n,k))，O(n^2) 时间、O(n) 空间，支持任意模数。 */
template<class Mint> vector<Mint> ordered_bell_numbers(int n) {
    if(n<0)throw invalid_argument("negative limit");vector<Mint> result(n+1),row(n+1),fact(n+1);row[0]=fact[0]=result[0]=1;
    for(int i=1;i<=n;++i){fact[i]=fact[i-1]*Mint(i);for(int k=i;k>=1;--k)row[k]=row[k-1]+Mint(k)*row[k];row[0]=0;for(int k=1;k<=i;++k)result[i]+=row[k]*fact[k];}return result;
}
} // namespace xk
