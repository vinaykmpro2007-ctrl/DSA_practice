// Longest Subarray with Sum K  --  POSITIVES (and zeros) only
// Brute - Better - Optimal
// Based on Striver's A2Z DSA video: https://youtu.be/frf7qxiN2qU
//
// Compile: g++ -std=c++17 longest_subarray_positives.cpp -o pos && ./pos

#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------------
// BRUTE FORCE: O(n^3) time, O(1) space
// Generate every subarray [i..j] and add its elements with a 3rd loop.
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
// BETTER: prefix sum + hashing, O(n) time, O(n) space
// (O(n log n) if an ordered map is used instead of unordered_map)
// Store each prefix sum with its FIRST index. At index i, if (sum - k)
// was seen earlier, the part between that index and i has sum k.
// ---------------------------------------------------------------------
int better(vector<int>& a, int k) {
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

// ---------------------------------------------------------------------
// OPTIMAL: two pointers (sliding window), O(n) time, O(1) space
// Works ONLY for non-negative numbers: adding never decreases the sum
// and removing never increases it, so we can safely shrink the window
// when sum > k.
// ---------------------------------------------------------------------
int optimal(vector<int>& a, int k) {
    int left = 0, maxLen = 0;
    long long sum = 0;
    for (int right = 0; right < (int)a.size(); right++) {
        sum += a[right];
        while (sum > k && left <= right) sum -= a[left++];   // shrink
        if (sum == k) maxLen = max(maxLen, right - left + 1);
    }
    return maxLen;
}

int main() {
    int n, k;
    cout << "Enter size of array: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter " << n << " elements (0 or positive only): ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] < 0) {
            cout << "Negative number found! Use the negatives file instead.\n";
            return 1;
        }
    }
    cout << "Enter k: ";
    cin >> k;

    // Example: 2 3 5 1 9 with k = 10  ->  3  ({2, 3, 5})
    cout << "Brute   : " << bruteForce(a, k) << "\n";
    cout << "Better  : " << better(a, k) << "\n";
    cout << "Optimal : " << optimal(a, k) << "\n";
    return 0;
}