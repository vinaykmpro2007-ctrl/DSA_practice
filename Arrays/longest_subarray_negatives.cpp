// Longest Subarray with Sum K  --  POSITIVES + NEGATIVES
// Brute - Better - Optimal
// Based on Striver's A2Z DSA video: https://youtu.be/frf7qxiN2qU
//
// Compile: g++ -std=c++17 longest_subarray_negatives.cpp -o neg && ./neg
//
// NOTE: Two pointers does NOT work when negatives are present (shrinking
// the window can push the sum the wrong way), so hashing is the optimal.

#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------------
// BRUTE FORCE: O(n^3) time, O(1) space
// Generate every subarray [i..j] and add its elements with a 3rd loop.
// Works for any numbers because it checks every subarray.
// ---------------------------------------------------------------------
int bruteForce(vector<int>& a, int k) {
    int n = a.size(), maxLen = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            long long sum = 0;
            for (int x = i; x <= j; x++) sum += a[x];
            if (sum == k) maxLen = max(maxLen, j - i + 1);
        }
    }
    return maxLen;
}

// ---------------------------------------------------------------------
// BETTER: running sum, O(n^2) time, O(1) space
// Remove the 3rd loop: for each start index i, keep adding a[j] as j moves.
// ---------------------------------------------------------------------
int better(vector<int>& a, int k) {
    int n = a.size(), maxLen = 0;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += a[j];
            if (sum == k) maxLen = max(maxLen, j - i + 1);
        }
    }
    return maxLen;
}

// ---------------------------------------------------------------------
// OPTIMAL: prefix sum + hashing, O(n) time, O(n) space
// If prefix[i] - prefix[s] == k, the elements after index s up to i sum to k.
// So at each i we look for (prefix - k) among earlier prefix sums.
// Store only the FIRST index of each prefix sum: zeros/negatives can repeat
// a prefix sum, and the earlier index gives the longer subarray.
// ---------------------------------------------------------------------
int optimal(vector<int>& a, int k) {
    unordered_map<long long, int> mp;   // prefix sum -> first index
    long long sum = 0;
    int maxLen = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        sum += a[i];
        if (sum == k) maxLen = max(maxLen, i + 1);      // subarray from index 0

        long long rem = sum - k;
        if (mp.count(rem)) maxLen = max(maxLen, i - mp[rem]);

        if (!mp.count(sum)) mp[sum] = i;                // keep FIRST index only
    }
    return maxLen;
}

int main() {
    int n, k;
    cout << "Enter size of array: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter " << n << " elements (positives and negatives allowed): ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Enter k: ";
    cin >> k;

    // Example: 1 -1 5 -2 3 with k = 3  ->  4  ({1, -1, 5, -2})
    cout << "Brute   : " << bruteForce(a, k) << "\n";
    cout << "Better  : " << better(a, k) << "\n";
    cout << "Optimal : " << optimal(a, k) << "\n";
    return 0;
}