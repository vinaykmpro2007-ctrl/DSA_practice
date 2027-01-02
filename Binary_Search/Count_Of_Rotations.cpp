#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    // Returns the index of the minimum element
    int findMinIndex(vector<int>& nums) {
        int ans = INT_MAX;
        int index = -1;
        int low = 0;
        int high = nums.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            // Whole range is sorted
            if (nums[low] <= nums[high]) {
                if (nums[low] < ans) {
                    ans = nums[low];
                    index = low;
                }
                break;
            }

            if (nums[low] <= nums[mid]) {   // left half sorted
                if (nums[low] < ans) {
                    ans = nums[low];
                    index = low;
                }
                low = mid + 1;
            } else {                        // right half sorted
                if (nums[mid] < ans) {
                    ans = nums[mid];
                    index = mid;
                }
                high = mid - 1;
            }
        }
        return index;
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
    int k = obj.findMinIndex(nums);

    cout << "Minimum element: " << nums[k] << endl;
    cout << "Number of rotations: " << k << endl;

    return 0;
}