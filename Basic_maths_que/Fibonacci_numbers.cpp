#include <iostream>
#include <vector>
#include <cmath>
#include <utility>
using namespace std;
typedef unsigned long long ull;

// 1. Recursion: O(2^n) time, O(n) space
ull recursive(int n) {
    if (n <= 1) return n;
    return recursive(n - 1) + recursive(n - 2);
}

// 2. Memoization: O(n) time, O(n) space
ull memo(int n, vector<ull>& dp) {
    if (n <= 1) return n;
    if (dp[n]) return dp[n];
    return dp[n] = memo(n - 1, dp) + memo(n - 2, dp);
}

// 3. Tabulation: O(n) time, O(n) space
ull tabulation(int n) {
    if (n <= 1) return n;
    vector<ull> dp(n + 1);
    dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

// 4. Two variables: O(n) time, O(1) space (best choice)
ull iterative(int n) {
    ull a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        ull next = a + b;
        a = b;
        b = next;
    }
    return a;
}

// 5. Matrix exponentiation: O(log n) time, O(1) space
void multiply(ull a[2][2], ull b[2][2]) {
    ull c[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++)
                c[i][j] += a[i][k] * b[k][j];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            a[i][j] = c[i][j];
}

ull matrix(int n) {
    ull res[2][2] = {{1, 0}, {0, 1}};
    ull base[2][2] = {{1, 1}, {1, 0}};
    while (n > 0) {
        if (n & 1) multiply(res, base);
        multiply(base, base);
        n >>= 1;
    }
    return res[0][1];
}

// 6. Fast doubling: O(log n) time, O(log n) space
pair<ull, ull> doubling(int n) {   // {F(n), F(n+1)}
    if (n == 0) return make_pair(0ULL, 1ULL);
    pair<ull, ull> p = doubling(n / 2);
    ull a = p.first;
    ull b = p.second;
    ull c = a * (2 * b - a);
    ull d = a * a + b * b;
    if (n % 2) return make_pair(d, c + d);
    return make_pair(c, d);
}

// 7. Binet's formula: inexact for large n (about n > 70)
ull binet(int n) {
    double phi = (1 + sqrt(5.0)) / 2;
    return llround(pow(phi, n) / sqrt(5.0));
}

int main() {
    int n;
    cout << "Enter n (0-92): ";
    if (!(cin >> n) || n < 0 || n > 92) {
        cout << "Invalid input" << endl;
        return 1;
    }

    vector<ull> dp(n + 1, 0);
    if (n <= 40) cout << "Recursion:     " << recursive(n) << endl;
    cout << "Memoization:   " << memo(n, dp) << endl;
    cout << "Tabulation:    " << tabulation(n) << endl;
    cout << "Two variables: " << iterative(n) << endl;
    cout << "Matrix:        " << matrix(n) << endl;
    cout << "Fast doubling: " << doubling(n).first << endl;
    cout << "Binet:         " << binet(n) << endl;
    return 0;
}