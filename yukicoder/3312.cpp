#include <bits/stdc++.h>
using namespace std;

bool samePattern(const string& a, const string& b) {
    int mp1[26] = {0}, mp2[10] = {0};
    for (int i = 0; i < a.size(); i++) {
        int x = a[i] - 'a', y = b[i] - '0';
        if (mp1[x] != mp2[y]) return false;
        mp1[x] = mp2[y] = i + 1;
    }
    return true;
}

bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int main() {
    string S;
    cin >> S;
    int len = S.size();
    int low = (len == 1 ? 2 : pow(10, len - 1));
    int high = pow(10, len) - 1;

    for (int p = low; p <= high; p++) {
        string T = to_string(p);
        if (samePattern(S, T) && isPrime(p)) {
            cout << p;
            return 0;
        }
    }
    cout << -1;
    return 0;
}