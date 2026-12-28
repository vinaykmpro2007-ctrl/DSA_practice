#include <iostream>
#include <vector>
using namespace std;

// Count the primes strictly less than n (LeetCode 204)

// 1. Brute force: try every divisor. TC O(n^2), SC O(1)
int brute(int n) {
    int count = 0;
    for (int i = 2; i < n; i++) {
        bool prime = true;
        for (int d = 2; d < i; d++)
            if (i % d == 0) { prime = false; break; }
        if (prime) count++;
    }
    return count;
}

// 2. Check divisors only up to sqrt(i). TC O(n sqrt n), SC O(1)
int sqrtCheck(int n) {
    int count = 0;
    for (int i = 2; i < n; i++) {
        bool prime = true;
        for (int d = 2; d <= i / d; d++)
            if (i % d == 0) { prime = false; break; }
        if (prime) count++;
    }
    return count;
}

// 3. Sieve: cross out multiples of each prime. TC O(n log log n), SC O(n)
int sieve(int n) {
    if (n <= 2) return 0;
    vector<bool> isPrime(n, true);
    int count = 0;
    for (long long p = 2; p < n; p++) {
        if (!isPrime[p]) continue;
        count++;
        for (long long m = p * p; m < n; m += p)
            isPrime[m] = false;
    }
    return count;
}

// 4. Sieve on odd numbers only (fastest here). TC O(n log log n), SC O(n)
int oddSieve(int n) {
    if (n <= 2) return 0;
    vector<bool> composite(n, false);
    int count = n / 2;
    for (long long i = 3; i * i < n; i += 2) {
        if (composite[i]) continue;
        for (long long j = i * i; j < n; j += 2 * i)
            if (!composite[j]) { composite[j] = true; count--; }
    }
    return count;
}

// 5. Linear sieve: each composite is marked once. TC O(n), SC O(n)
int linearSieve(int n) {
    if (n <= 2) return 0;
    vector<bool> composite(n, false);
    vector<int> primes;
    for (int i = 2; i < n; i++) {
        if (!composite[i]) primes.push_back(i);
        for (int p : primes) {
            if ((long long)i * p >= n) break;
            composite[i * p] = true;
            if (i % p == 0) break;
        }
    }
    return primes.size();
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    // brute force is too slow for large n
    if (n <= 100000) cout << "Brute force  : " << brute(n) << endl;
    cout << "Sqrt check   : " << sqrtCheck(n) << endl;
    cout << "Sieve        : " << sieve(n) << endl;
    cout << "Odd sieve    : " << oddSieve(n) << endl;
    cout << "Linear sieve : " << linearSieve(n) << endl;
    return 0;
}