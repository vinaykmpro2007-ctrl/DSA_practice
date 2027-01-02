#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;
// TC=O(logn)
//SC=O(1)
class Solution {
public:
    int findMin(vector<int>& nums) {
        int ans = INT_MAX;
        int low = 0;
        int high = nums.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            // Whole range is sorted
            if (nums[low] <= nums[high]) {
                ans = min(ans, nums[low]);
                break;
            }

            if (nums[low] <= nums[mid]) {   // left half sorted
                ans = min(ans, nums[low]);
                low = mid + 1;
            } else {                        // right half sorted
                ans = min(ans, nums[mid]);
                high = mid - 1;
            }
        }
        return ans;
    }
};

int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Array must have at least one element." << endl;
        return 1;
    }

    vector<int> nums(n);
    cout << "Enter the rotated sorted array (distinct elements): ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution obj;
    cout << "Minimum element: " << obj.findMin(nums) << endl;

    return 0;
}