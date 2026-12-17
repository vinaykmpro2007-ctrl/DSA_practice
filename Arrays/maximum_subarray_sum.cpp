/*
 * ============================================================
 *  MAXIMUM SUBARRAY SUM (Kadane's Algorithm)
 * ============================================================
 *
 * PROBLEM
 * -------
 * Given an integer array, find the contiguous subarray (containing
 * at least one element) that has the largest sum, and return that sum.
 *
 * Example:
 *   Input : [-2, 1, -3, 4, -1, 2, 1, -5, 4]
 *   Output: 6      (subarray [4, -1, 2, 1])
 *
 * Three approaches are given below, from slowest to fastest.
 */
#include <bits/stdc++.h>
using namespace std;
/*
 * ------------------------------------------------------------
 * 1) BRUTE FORCE
 * ------------------------------------------------------------
 * Idea:
 *   Generate EVERY subarray using three loops:
 *     - i : starting index
 *     - j : ending index
 *     - k : walk from i to j and add the elements
 *   Keep the maximum sum seen.
 *
 * Time Complexity : O(n^3)
 * Space Complexity: O(1)
 */
int maxSubArrayBrute(vector<int>& nums) {
    int n = nums.size();
    int maxi = INT_MIN;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int sum = 0;
            for (int k = i; k <= j; k++) {
                sum += nums[k];
            }
            maxi = max(maxi, sum);
        }
    }
    return maxi;
}
/*
 * ------------------------------------------------------------
 * 2) BETTER
 * ------------------------------------------------------------
 * Idea:
 *   The third loop is wasteful. For a fixed start i, as j moves
 *   right we can simply keep ADDING nums[j] to a running sum
 *   instead of recomputing the whole subarray from scratch.
 *
 * Time Complexity : O(n^2)
 * Space Complexity: O(1)
 */
int maxSubArrayBetter(vector<int>& nums) {
    int n = nums.size();
    int maxi = INT_MIN;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];          // extend the subarray by one element
            maxi = max(maxi, sum);
        }
    }
    return maxi;
}
/*
 * ------------------------------------------------------------
 * 3) OPTIMAL  -  KADANE'S ALGORITHM
 * ------------------------------------------------------------
 * Idea:
 *   Walk through the array once, keeping a running sum.
 *     - Add the current element to the running sum.
 *     - Update the answer with the best running sum seen so far.
 *     - If the running sum becomes NEGATIVE, it can only hurt any
 *       subarray that continues from here, so drop it and start
 *       fresh (set sum = 0) from the next element.
 *
 *   Note: the answer is updated BEFORE resetting sum, so arrays
 *   where all numbers are negative still give the correct result
 *   (the largest single element).
 *
 * Time Complexity : O(n)
 * Space Complexity: O(1)
 */
int maxSubArrayOptimal(vector<int>& nums) {
    int maxi = INT_MIN;
    int sum = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];
        maxi = max(maxi, sum);
        if (sum < 0) sum = 0;        // negative prefix is useless, restart
    }
    return maxi;
}

/*
 * BONUS: Optimal approach that also prints the subarray itself.
 * We remember where the current running sum started (start), and
 * update ansStart / ansEnd whenever a new maximum is found.
 */
int maxSubArrayWithPrint(vector<int>& nums) {
    int maxi = INT_MIN;
    int sum = 0;
    int start = 0, ansStart = -1, ansEnd = -1;

    for (int i = 0; i < (int)nums.size(); i++) {
        if (sum == 0) start = i;     // a new subarray begins here
        sum += nums[i];
        if (sum > maxi) {
            maxi = sum;
            ansStart = start;
            ansEnd = i;
        }
        if (sum < 0) sum = 0;
    }
    cout << "Subarray with maximum sum: [";
    for (int i = ansStart; i <= ansEnd; i++) {
        cout << nums[i];
        if (i != ansEnd) cout << ", ";
    }
    cout << "]" << endl;
    return maxi;
}
int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;
    vector<int> nums(n);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << "\nBrute   (O(n^3)) : " << maxSubArrayBrute(nums) << endl;
    cout << "Better  (O(n^2)) : " << maxSubArrayBetter(nums) << endl;
    cout << "Optimal (O(n))   : " << maxSubArrayOptimal(nums) << endl;
    cout << endl;
    int result = maxSubArrayWithPrint(nums);
    cout << "Maximum subarray sum = " << result << endl;
    return 0;
}