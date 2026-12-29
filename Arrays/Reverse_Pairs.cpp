// Reverse pairs: i < j and a[i] > 2 * a[j]
#include <bits/stdc++.h>
using namespace std;

// 1. Brute force: check every pair.  O(n^2) time, O(1) space
long long bruteForce(const vector<int>& a) {
    long long count = 0;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = i + 1; j < a.size(); j++)
            if (a[i] > 2LL * a[j]) count++;
    return count;
}

// 2. Merge sort (optimal): count, then merge.  O(n log n) time, O(n) space
long long mergeSort(vector<int>& a, int low, int high) {
    if (low >= high) return 0;
    int mid = low + (high - low) / 2;
    long long count = mergeSort(a, low, mid) + mergeSort(a, mid + 1, high);

    int right = mid + 1;
    for (int i = low; i <= mid; i++) {
        while (right <= high && a[i] > 2LL * a[right]) right++;
        count += right - (mid + 1);
    }
    inplace_merge(a.begin() + low, a.begin() + mid + 1, a.begin() + high + 1);
    return count;
}

long long mergeSortMethod(vector<int> a) {   // copy keeps the original unchanged
    return mergeSort(a, 0, (int)a.size() - 1);
}

// Helpers for methods 3 and 4
vector<int> sortedUnique(vector<int> s) {
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    return s;
}

// how many distinct values v satisfy 2 * v < x
int smallerThanHalf(const vector<int>& s, int x) {
    return partition_point(s.begin(), s.end(),
                           [x](int v) { return 2LL * v < x; }) - s.begin();
}

// 3. Fenwick tree: go right to left.  O(n log n) time, O(n) space
long long fenwickMethod(const vector<int>& a) {
    vector<int> s = sortedUnique(a);
    int m = s.size();
    vector<int> bit(m + 1, 0);
    long long count = 0;

    for (int i = (int)a.size() - 1; i >= 0; i--) {
        for (int x = smallerThanHalf(s, a[i]); x > 0; x -= x & -x) count += bit[x];
        int pos = lower_bound(s.begin(), s.end(), a[i]) - s.begin() + 1;
        for (; pos <= m; pos += pos & -pos) bit[pos]++;
    }
    return count;
}

// 4. Segment tree: same idea.  O(n log n) time, O(n) space
long long segmentTreeMethod(const vector<int>& a) {
    vector<int> s = sortedUnique(a);
    int m = s.size();
    vector<int> tree(2 * m, 0);
    long long count = 0;

    for (int i = (int)a.size() - 1; i >= 0; i--) {
        for (int l = m, r = m + smallerThanHalf(s, a[i]); l < r; l >>= 1, r >>= 1) {
            if (l & 1) count += tree[l++];
            if (r & 1) count += tree[--r];
        }
        int pos = lower_bound(s.begin(), s.end(), a[i]) - s.begin() + m;
        for (; pos > 0; pos >>= 1) tree[pos]++;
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
    cout << "\nSegment tree : " << segmentTreeMethod(a) << endl;
    return 0;
}
