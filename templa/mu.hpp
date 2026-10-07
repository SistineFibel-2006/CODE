/* mu(N) :
-	mu(1) = 1
- mu(x) = 0, x 可以被 p_i^2 整除
- mu(x) = (-1)^k, x 是 k 个质数之积
*/
int mu(int N) {
	int ans = 1;
	for(int i = 2; i * i <= N; i ++) {
		if(N % i) continue;
		if(N % (i * i) == 0) return 0;
		while(N % i == 0) N /= i, ans *= -1;
	}
	if(N > 1) ans *= -1;
	return ans;
} // cal mu(N) in O(\sqrt{N})


V<int> mu(int n) {
  V<int> mu(n + 1), primes;
  V<bool> not_prime(n + 1);
  primes.reserve(n);
  mu[1] = 1;
  for (int x = 2; x <= n; ++x) {
    if (!not_prime[x]) {
      primes.push_back(x);
      mu[x] = -1;
    }
    for (int p : primes) {
      if (x * p > n) break;
      not_prime[x * p] = true;
      if (x % p == 0) {
        mu[x * p] = 0;
        break;
      } else {
        mu[x * p] = -mu[x];
      }
    }
  }
  return mu;
} // cal mu(1) - mu(N) in O(N)