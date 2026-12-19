/*
 * NEXT PERMUTATION
 *
 * Task: rearrange the array into the next bigger arrangement.
 * If it is already the biggest (descending), make it the smallest (ascending).
 *
 *   [1, 2, 3] -> [1, 3, 2]
 *   [3, 2, 1] -> [1, 2, 3]
 *   [1, 1, 5] -> [1, 5, 1]
 *
 * IDEA (3 steps)
 *
 * 1. Find the break point.
 *    Go from the right and find the first spot where nums[i] < nums[i+1].
 *    Everything to the right of it is in descending order (already the biggest).
 *    If there is no such spot, just reverse the whole array and stop.
 *
 * 2. Swap.
 *    From the right, find the first number bigger than nums[break point].
 *    Swap those two.
 *
 * 3. Reverse the right part.
 *    Reverse everything after the break point to make it as small as possible.
 *
 * EXAMPLE: [1, 3, 5, 4, 2]
 *   Step 1: break point is 3 (3 < 5)
 *   Step 2: first number from the right bigger than 3 is 4 -> swap -> [1, 4, 5, 3, 2]
 *   Step 3: reverse after the 4 -> [1, 4, 2, 3, 5]
 *
 * Time: O(n)   Space: O(1)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void nextPermutation(vector<int>& nums) {
    int n = nums.size();
    int ind = -1;

    // Step 1: find the break point
    for (int i = n - 2; i >= 0; i--) {
        if (nums[i] < nums[i + 1]) {
            ind = i;
            break;
        }
    }

    // No break point: array is the biggest, so make it the smallest
    if (ind == -1) {
        reverse(nums.begin(), nums.end());
        return;
    }

    // Step 2: swap with the first bigger number from the right
    for (int i = n - 1; i > ind; i--) {
        if (nums[i] > nums[ind]) {
            swap(nums[i], nums[ind]);
            break;
        }
    }

    // Step 3: reverse the right part
    reverse(nums.begin() + ind + 1, nums.end());
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    nextPermutation(nums);

    cout << "Next permutation: ";
    for (int x : nums) {
        cout << x << " ";
    }
    cout << endl;

    return 0;
}