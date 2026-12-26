// Merge two sorted arrays (LeetCode 88): all common approaches
// nums1 has size m+n (last n slots empty), nums2 has size n
// TC = time complexity, SC = extra space

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

// 1. Copy and sort (brute force)
// TC: O((m+n) log(m+n))   SC: O(log(m+n)) for sort
void copyAndSort(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    for (int j = 0; j < n; j++)
        nums1[m + j] = nums2[j];
    sort(nums1.begin(), nums1.end());
}

// 2. Min heap: push everything, pop in order
// TC: O((m+n) log(m+n))   SC: O(m+n)
void minHeap(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < m; i++) pq.push(nums1[i]);
    for (int x : nums2) pq.push(x);

    for (int k = 0; k < m + n; k++) {
        nums1[k] = pq.top();
        pq.pop();
    }
}

// 3. Extra array with two pointers (merge step of merge sort)
// TC: O(m+n)   SC: O(m+n)
void extraArray(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    vector<int> res;
    int i = 0, j = 0;

    while (i < m && j < n) {
        if (nums1[i] <= nums2[j]) res.push_back(nums1[i++]);
        else res.push_back(nums2[j++]);
    }
    while (i < m) res.push_back(nums1[i++]);
    while (j < n) res.push_back(nums2[j++]);

    nums1 = res;
}

// 4. Copy only the first array, then merge from the front
// TC: O(m+n)   SC: O(m)
void copyFirst(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    vector<int> temp(nums1.begin(), nums1.begin() + m);
    int i = 0, j = 0;

    for (int k = 0; k < m + n; k++) {
        if (j >= n || (i < m && temp[i] <= nums2[j]))
            nums1[k] = temp[i++];
        else
            nums1[k] = nums2[j++];
    }
}

// 5. Insert each element of nums2 into its place (insertion sort style)
// TC: O(n * (m+n))   SC: O(1)
void insertion(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    for (int j = 0; j < n; j++) {
        int i = m + j - 1;
        while (i >= 0 && nums1[i] > nums2[j]) {
            nums1[i + 1] = nums1[i];   // shift right
            i--;
        }
        nums1[i + 1] = nums2[j];
    }
}

// 6. Swap the large and small elements, then sort both parts
// TC: O(m log m + n log n)   SC: O(log m + log n) for sort
void swapAndSort(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    vector<int> b = nums2;   // copy only to keep input unchanged
    int i = m - 1, j = 0;

    while (i >= 0 && j < n && nums1[i] > b[j])
        swap(nums1[i--], b[j++]);

    sort(nums1.begin(), nums1.begin() + m);
    sort(b.begin(), b.end());

    for (int k = 0; k < n; k++)
        nums1[m + k] = b[k];
}

// 7. Gap method (shell sort idea)
// TC: O((m+n) log(m+n))   SC: O(1)
void gapMethod(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    for (int j = 0; j < n; j++)
        nums1[m + j] = nums2[j];

    int len = m + n;
    int gap = (len + 1) / 2;

    while (gap > 0) {
        for (int i = 0; i + gap < len; i++)
            if (nums1[i] > nums1[i + gap])
                swap(nums1[i], nums1[i + gap]);
        if (gap == 1) break;
        gap = (gap + 1) / 2;
    }
}

// 8. STL merge
// TC: O(m+n)   SC: O(m+n)
void stlMerge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    vector<int> res(m + n);
    merge(nums1.begin(), nums1.begin() + m,
          nums2.begin(), nums2.end(), res.begin());
    nums1 = res;
}

// 9. Three pointers from the back (BEST for LC 88)
// TC: O(m+n)   SC: O(1)
void threePointers(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    int i = m - 1, j = n - 1, k = m + n - 1;

    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j])
            nums1[k--] = nums1[i--];
        else
            nums1[k--] = nums2[j--];
    }
}

void print(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {
    int m, n;
    cout << "Enter m and n: ";
    cin >> m >> n;

    vector<int> nums1(m + n, 0), nums2(n);

    cout << "Enter " << m << " sorted elements of array 1: ";
    for (int i = 0; i < m; i++) cin >> nums1[i];

    cout << "Enter " << n << " sorted elements of array 2: ";
    for (int i = 0; i < n; i++) cin >> nums2[i];

    void (*methods[])(vector<int>&, int, vector<int>&, int) = {
        copyAndSort, minHeap, extraArray, copyFirst, insertion,
        swapAndSort, gapMethod, stlMerge, threePointers
    };
    const char* names[] = {
        "Copy and sort", "Min heap", "Extra array", "Copy first array",
        "Insertion", "Swap and sort", "Gap method", "STL merge",
        "Three pointers"
    };

    for (int t = 0; t < 9; t++) {
        vector<int> a = nums1;   // fresh copy for each method
        methods[t](a, m, nums2, n);
        cout << t + 1 << ". " << names[t] << ": ";
        print(a);
    }
    return 0;
}