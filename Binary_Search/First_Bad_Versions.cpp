// LeetCode 278: First Bad Version
#include <iostream>
using namespace std;

int bad;   // used only for testing

bool isBadVersion(int version) {
    return version >= bad;
}

// Approach 1: Linear search (too slow for large n on LeetCode)
// Check versions one by one.
// Time: O(n), Space: O(1)
int linearSearch(int n) {
    for (int i = 1; i < n; i++)
        if (isBadVersion(i))
            return i;
    return n;
}

// Approach 2: Binary search, iterative (best)
// Bad -> keep mid and go left. Good -> go right.
// Time: O(log n), Space: O(1)
int binaryIterative(int n) {
    int low = 1, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (isBadVersion(mid))
            high = mid;
        else
            low = mid + 1;
    }
    return low;
}

// Approach 3: Binary search, recursive
// Same idea using function calls.
// Time: O(log n), Space: O(log n)
int binaryRecursive(int low, int high) {
    if (low == high)
        return low;
    int mid = low + (high - low) / 2;
    if (isBadVersion(mid))
        return binaryRecursive(low, mid);
    return binaryRecursive(mid + 1, high);
}

int main() {
    int n;

    cout << "Enter total number of versions: ";
    cin >> n;
    cout << "Enter the first bad version (1 to " << n << "): ";
    cin >> bad;

    cout << "Linear:    " << linearSearch(n) << endl;
    cout << "Iterative: " << binaryIterative(n) << endl;
    cout << "Recursive: " << binaryRecursive(1, n) << endl;
    return 0;
}