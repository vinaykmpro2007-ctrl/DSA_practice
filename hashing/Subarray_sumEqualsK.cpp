/*
    SUBARRAY SUM EQUALS K
    Given an array and a number k, count the subarrays (continuous parts)
    whose sum is k.

    Example: nums = {1, 1, 1}, k = 2  ->  answer = 2
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

/*  APPROACH 1: Brute force
    Try every start (i) and end (j), then add the elements between them.
    Time: O(n^3)   Space: O(1)
*/
int bruteForce(vector<int>& nums, int k) {
    int n = nums.size(), cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int sum = 0;
            for (int x = i; x <= j; x++)
                sum += nums[x];

            if (sum == k) cnt++;
        }
    }
    return cnt;
}

/*  APPROACH 2: Better
    Keep a running sum for each start, so the third loop is not needed.
    Time: O(n^2)   Space: O(1)
*/
int better(vector<int>& nums, int k) {
    int n = nums.size(), cnt = 0;

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];            // extend the subarray by one element
            if (sum == k) cnt++;
        }
    }
    return cnt;
}

/*  APPROACH 3: Optimal (prefix sum + hashmap)
    presum = sum from index 0 to the current index.
    A subarray ending here has sum k if an earlier prefix sum was presum - k.
    The map stores how many times each prefix sum has appeared.
    mpp[0] = 1 counts subarrays that start at index 0.
    Works with positive, negative and zero values.
    Time: O(n) on average   Space: O(n)
*/
int optimal(vector<int>& nums, int k) {
    unordered_map<int, int> mpp;
    mpp[0] = 1;
    int presum = 0, cnt = 0;

    for (int num : nums) {
        presum += num;
        cnt += mpp[presum - k];        // count matching earlier prefixes
        mpp[presum]++;                 // store the current prefix
    }
    return cnt;
}

/*  SPECIAL CASE: Sliding window (ONLY when all elements are positive)
    Grow the window on the right.
    If the sum becomes bigger than k, shrink the window from the left.
    Time: O(n)   Space: O(1)
*/
int slidingWindow(vector<int>& nums, int k) {
    int n = nums.size(), left = 0, sum = 0, cnt = 0;

    for (int right = 0; right < n; right++) {
        sum += nums[right];

        while (left <= right && sum > k)
            sum -= nums[left++];

        if (sum == k && left <= right) cnt++;
    }
    return cnt;
}

int main() {
    int n, k;

    cout << "Enter size of array: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter array elements: ";
    bool allPositive = true;
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
        if (nums[i] <= 0) allPositive = false;
    }

    cout << "Enter k: ";
    cin >> k;

    cout << "\nBrute force    : " << bruteForce(nums, k) << endl;
    cout << "Better         : " << better(nums, k) << endl;
    cout << "Optimal        : " << optimal(nums, k) << endl;

    if (allPositive)
        cout << "Sliding window : " << slidingWindow(nums, k) << endl;
    else
        cout << "Sliding window : skipped (needs all positive elements)" << endl;

    return 0;
}