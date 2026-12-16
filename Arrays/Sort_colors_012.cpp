/*
  Sort an array of 0s, 1s and 2s  (LeetCode 75 - Sort Colors)
  Topic: Dutch National Flag Algorithm (takeUforward / Striver)

  Brute   : sort()                 -> TC O(n log n), SC O(1)
  Better  : count 0s, 1s, 2s       -> TC O(2n),      SC O(1)   (two passes)
  Optimal : Dutch National Flag    -> TC O(n),       SC O(1)   (one pass)
*/

#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------
// 1) BRUTE FORCE: just sort the array
// ---------------------------------------------------------------
void bruteSort(vector<int> &arr) {
    sort(arr.begin(), arr.end());
}

// ---------------------------------------------------------------
// 2) BETTER: count the number of 0s, 1s and 2s, then overwrite
//    Pass 1: count.  Pass 2: fill 0s, then 1s, then 2s.
// ---------------------------------------------------------------
void betterSort(vector<int> &arr) {
    int cnt0 = 0, cnt1 = 0, cnt2 = 0;

    for (int x : arr) {
        if (x == 0) cnt0++;
        else if (x == 1) cnt1++;
        else cnt2++;
    }

    for (int i = 0; i < cnt0; i++) arr[i] = 0;
    for (int i = cnt0; i < cnt0 + cnt1; i++) arr[i] = 1;
    for (int i = cnt0 + cnt1; i < (int)arr.size(); i++) arr[i] = 2;
}

// ---------------------------------------------------------------
// 3) OPTIMAL: Dutch National Flag algorithm (3 pointers, one pass)
//
//    Regions of the array at any moment:
//      [0 .. low-1]    -> all 0s   (sorted)
//      [low .. mid-1]  -> all 1s   (sorted)
//      [mid .. high]   -> unknown  (unsorted)
//      [high+1 .. n-1] -> all 2s   (sorted)
//
//    Look at arr[mid]:
//      0 -> swap(arr[low], arr[mid]); low++; mid++
//      1 -> mid++
//      2 -> swap(arr[mid], arr[high]); high--   (do NOT move mid,
//           because the element swapped in from high is unchecked)
// ---------------------------------------------------------------
void optimalSort(vector<int> &arr) {
    int low = 0, mid = 0, high = (int)arr.size() - 1;

    while (mid <= high) {
        if (arr[mid] == 0) {
            swap(arr[low], arr[mid]);
            low++;
            mid++;
        } else if (arr[mid] == 1) {
            mid++;
        } else {  // arr[mid] == 2
            swap(arr[mid], arr[high]);
            high--;
        }
    }
}

// ---------------------------------------------------------------
// Driver: runs all three approaches on the same input
// ---------------------------------------------------------------
void printArr(const string &label, const vector<int> &arr) {
    cout << label << ": ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
}

int main() {
    vector<int> input = {2, 0, 2, 1, 1, 0, 1, 2, 0};

    vector<int> a = input, b = input, c = input;

    printArr("Input  ", input);

    bruteSort(a);
    printArr("Brute  ", a);

    betterSort(b);
    printArr("Better ", b);

    optimalSort(c);
    printArr("Optimal", c);

    return 0;
}