#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
using namespace std;

// 1. Brute force: every subarray, multiply each one. O(n^3) time, O(1) space
int bruteForce(const vector<int>& a) {
    int n = a.size(), best = INT_MIN;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            int p = 1;
            for (int k = i; k <= j; k++) p *= a[k];
            best = max(best, p);
        }
    return best;
}

// 2. Better: extend the product from each start. O(n^2) time, O(1) space
int better(const vector<int>& a) {
    int n = a.size(), best = INT_MIN;
    for (int i = 0; i < n; i++) {
        int p = 1;
        for (int j = i; j < n; j++) {
            p *= a[j];
            best = max(best, p);
        }
    }
    return best;
}

// 3. Prefix-suffix: scan from both ends, reset after zero. O(n) time, O(1) space
int prefixSuffix(const vector<int>& a) {
    int n = a.size(), best = INT_MIN, pre = 1, suf = 1;
    for (int i = 0; i < n; i++) {
        if (pre == 0) pre = 1;
        if (suf == 0) suf = 1;
        pre *= a[i];
        suf *= a[n - i - 1];
        best = max({best, pre, suf});
    }
    return best;
}

// 4. Kadane (DP): track max and min ending here. O(n) time, O(1) space
int kadane(const vector<int>& a) {
    int hi = a[0], lo = a[0], best = a[0];
    for (size_t i = 1; i < a.size(); i++) {
        if (a[i] < 0) swap(hi, lo);  // a negative flips max and min
        hi = max(a[i], hi * a[i]);
        lo = min(a[i], lo * a[i]);
        best = max(best, hi);
    }
    return best;
}

int main() {
    int n;
    cout << "Enter the number of elements: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid size" << endl;
        return 1;
    }

    vector<int> a(n);
    cout << "Enter the elements: ";
    for (int& x : a) {
        if (!(cin >> x)) {
            cout << "Invalid element" << endl;
            return 1;
        }
    }

    cout << "Brute force  : " << bruteForce(a) << endl;
    cout << "Better       : " << better(a) << endl;
    cout << "Prefix-suffix: " << prefixSuffix(a) << endl;
    cout << "Kadane       : " << kadane(a) << endl;
    return 0;
}