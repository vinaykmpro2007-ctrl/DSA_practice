// Count inversions: pairs (i, j) with i < j and a[i] > a[j]
#include <bits/stdc++.h>
using namespace std;

// 1. Brute force: check every pair.  Time O(n^2), Space O(1)
long long bruteForce(const vector<int>& a) {
    long long count = 0;
    int n = a.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i] > a[j]) count++;
    return count;
}

// 2. Merge sort (optimal).  Time O(n log n), Space O(n)
long long mergeCount(vector<int>& a, vector<int>& temp, int low, int high) {
    if (low >= high) return 0;
    int mid = low + (high - low) / 2;
    long long count = mergeCount(a, temp, low, mid)
                    + mergeCount(a, temp, mid + 1, high);

    int i = low, j = mid + 1, k = low;
    while (i <= mid && j <= high) {
        if (a[i] <= a[j]) temp[k++] = a[i++];
        else {
            count += mid - i + 1;   // a[i..mid] are all greater than a[j]
            temp[k++] = a[j++];
        }
    }
    while (i <= mid)  temp[k++] = a[i++];
    while (j <= high) temp[k++] = a[j++];
    for (int x = low; x <= high; x++) a[x] = temp[x];
    return count;
}

long long mergeSortMethod(vector<int> a) {   // copy, so original is unchanged
    vector<int> temp(a.size());
    return mergeCount(a, temp, 0, (int)a.size() - 1);
}

// Helper: map values to ranks 1..m (handles negatives and large values)
vector<int> compress(const vector<int>& a) {
    vector<int> s(a);
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    vector<int> r;
    for (int x : a)
        r.push_back(lower_bound(s.begin(), s.end(), x) - s.begin() + 1);
    return r;
}

// 3. Fenwick tree (BIT).  Time O(n log n), Space O(n)
long long fenwickMethod(const vector<int>& a) {
    vector<int> r = compress(a);
    int n = a.size();
    vector<int> bit(n + 1, 0);
    long long count = 0;

    for (int i = n - 1; i >= 0; i--) {
        // how many smaller elements are on the right
        for (int x = r[i] - 1; x > 0; x -= x & -x) count += bit[x];
        for (int x = r[i]; x <= n; x += x & -x) bit[x]++;
    }
    return count;
}

// 4. Segment tree (iterative).  Time O(n log n), Space O(n)
long long segmentTreeMethod(const vector<int>& a) {
    vector<int> r = compress(a);
    int n = a.size();
    vector<int> tree(2 * n, 0);
    long long count = 0;

    for (int i = n - 1; i >= 0; i--) {
        int pos = r[i] - 1;
        // sum of frequencies in [0, pos)
        for (int lo = n, hi = n + pos; lo < hi; lo >>= 1, hi >>= 1) {
            if (lo & 1) count += tree[lo++];
            if (hi & 1) count += tree[--hi];
        }
        for (int p = pos + n; p > 0; p >>= 1) tree[p]++;
    }
    return count;
}

int main() {
    int n;
    cout << "Enter size: ";
    if (!(cin >> n) || n < 0) return 1;

    vector<int> a(n);
    cout << "Enter elements: ";
    for (int& x : a) cin >> x;

    cout << "\nBrute force  : " << bruteForce(a);
    cout << "\nMerge sort   : " << mergeSortMethod(a);
    cout << "\nFenwick tree : " << fenwickMethod(a);
    cout << "\nSegment tree : " << segmentTreeMethod(a);
    cout << endl;
    return 0;
}