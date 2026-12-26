// Count all subarrays with XOR equal to k
#include <bits/stdc++.h>
using namespace std;

// 1. Brute force: O(n^3) time, O(1) space
// Check every subarray from scratch.
int bruteForce(const vector<int>& a, int k) {
    int n = a.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int xr = 0;
            for (int t = i; t <= j; t++) xr ^= a[t];
            if (xr == k) cnt++;
        }
    }
    return cnt;
}

// 2. Better: O(n^2) time, O(1) space
// Carry the XOR forward as j moves.
int better(const vector<int>& a, int k) {
    int n = a.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        int xr = 0;
        for (int j = i; j < n; j++) {
            xr ^= a[j];
            if (xr == k) cnt++;
        }
    }
    return cnt;
}

// 3. Optimal: O(n log n) time, O(n) space
// Count earlier prefixes equal to xr ^ k.
int optimal(const vector<int>& a, int k) {
    int xr = 0, cnt = 0;
    map<int, int> mpp;
    mpp[xr]++;                  // {0, 1}
    for (int num : a) {
        xr ^= num;
        cnt += mpp[xr ^ k];
        mpp[xr]++;
    }
    return cnt;
}

int main() {
    int n, k;
    cout << "Enter array size: ";
    cin >> n;

    vector<int> a(n);
    cout << "Enter " << n << " elements: ";
    for (int& x : a) cin >> x;

    cout << "Enter k: ";
    cin >> k;

    cout << "Brute force: " << bruteForce(a, k) << endl;
    cout << "Better:      " << better(a, k) << endl;
    cout << "Optimal:     " << optimal(a, k) << endl;
    return 0;
}