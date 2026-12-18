// Rearrange Array Elements by Sign - all approaches
// Same problem as LeetCode 2149.
//
// Variant 1: equal number of positives and negatives
//    Approach 1 - Brute force (two separate vectors)
//    Approach 2 - Optimal (single pass, two index pointers)
//    Approach 3 - In-place using rotation (O(1) extra space, O(n^2) time)
// Variant 2: positives and negatives can be UNEQUAL
//    Approach 4 - Alternate as long as possible, put leftovers at the end
//
// Order of positives among themselves and negatives among themselves is
// always preserved. The result always starts with a positive number.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ---------------------------------------------------------------
// Approach 1: Brute force
// Idea : Collect positives in one vector and negatives in another.
//        Then put pos[i] at index 2*i and neg[i] at index 2*i+1.
// Time : O(n) + O(n/2) = O(n)    Space: O(n) extra (pos + neg)
// ---------------------------------------------------------------
vector<int> bruteForce(const vector<int>& nums) {
    int n = nums.size();
    vector<int> pos, neg;
    for (int i = 0; i < n; i++) {
        if (nums[i] > 0) pos.push_back(nums[i]);
        else neg.push_back(nums[i]);
    }
    vector<int> ans(n);
    for (int i = 0; i < n / 2; i++) {
        ans[2 * i] = pos[i];       // even index -> positive
        ans[2 * i + 1] = neg[i];   // odd index  -> negative
    }
    return ans;
}

// ---------------------------------------------------------------
// Approach 2: Optimal (your solution)
// Idea : We already know positives go to 0,2,4,... and negatives
//        to 1,3,5,... So keep two pointers and place every element
//        directly in its final slot while scanning once.
// Time : O(n)    Space: O(n) for the answer (no extra helper arrays)
// ---------------------------------------------------------------
vector<int> optimal(const vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n, 0);
    int posIndex = 0, negIndex = 1;
    for (int i = 0; i < n; i++) {
        if (nums[i] > 0) {
            ans[posIndex] = nums[i];
            posIndex += 2;
        } else {
            ans[negIndex] = nums[i];
            negIndex += 2;
        }
    }
    return ans;
}

// ---------------------------------------------------------------
// Approach 3: In-place with rotation (no extra array)
// Idea : Walk i from left to right. Even i must hold a positive,
//        odd i must hold a negative. If nums[i] has the wrong sign,
//        find the next element j > i with the correct sign and
//        rotate nums[i..j] right by one so that nums[j] comes to
//        position i and everything else shifts one step (order kept).
// Time : O(n^2) worst case    Space: O(1) extra
// ---------------------------------------------------------------
vector<int> inPlaceRotate(vector<int> nums) {
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        bool needPositive = (i % 2 == 0);
        bool isPositive = nums[i] > 0;
        if (needPositive != isPositive) {
            int j = i + 1;
            while (j < n && ((nums[j] > 0) != needPositive)) j++;
            if (j == n) break;  // cannot fix (unequal counts)
            // move nums[j] to index i, shift nums[i..j-1] right by 1
            rotate(nums.begin() + i, nums.begin() + j, nums.begin() + j + 1);
        }
    }
    return nums;
}

// ---------------------------------------------------------------
// Approach 4: Unequal counts (Variant 2)
// Idea : Separate positives and negatives. Alternate pos, neg, pos,
//        neg ... while both have elements. Whatever is left in the
//        bigger group is appended at the end in original order.
// Time : O(n)    Space: O(n)
// ---------------------------------------------------------------
vector<int> unequalCounts(const vector<int>& nums) {
    vector<int> pos, neg;
    for (int x : nums) {
        if (x > 0) pos.push_back(x);
        else neg.push_back(x);
    }
    vector<int> ans;
    size_t i = 0, j = 0;
    while (i < pos.size() && j < neg.size()) {
        ans.push_back(pos[i++]);
        ans.push_back(neg[j++]);
    }
    while (i < pos.size()) ans.push_back(pos[i++]);   // leftover positives
    while (j < neg.size()) ans.push_back(neg[j++]);   // leftover negatives
    return ans;
}

void printVec(const string& label, const vector<int>& v) {
    cout << label;
    for (int x : v) cout << x << " ";
    cout << "\n";
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter " << n << " elements (non-zero integers):\n";
    for (int i = 0; i < n; i++) cin >> nums[i];

    int posCount = 0, negCount = 0;
    for (int x : nums) {
        if (x > 0) posCount++;
        else negCount++;
    }

    cout << "\nPositives: " << posCount << ", Negatives: " << negCount << "\n\n";

    if (posCount == negCount) {
        printVec("Approach 1 (Brute force)     : ", bruteForce(nums));
        printVec("Approach 2 (Optimal)         : ", optimal(nums));
        printVec("Approach 3 (In-place rotate) : ", inPlaceRotate(nums));
    } else {
        cout << "Counts are unequal, so Approaches 1-3 are skipped.\n";
    }
    printVec("Approach 4 (Unequal counts)  : ", unequalCounts(nums));

    return 0;
}