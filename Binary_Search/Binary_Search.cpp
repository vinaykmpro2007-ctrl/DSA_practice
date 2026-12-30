#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// TC=O(logn)
// SC=O(1)
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int low = 0;
        int high = nums.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (nums[mid] == target) return mid;
            else if (target > nums[mid]) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }
};

int main() {
    int n;
    cout << "Enter the number of elements: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid size" << endl;
        return 1;
    }

    vector<int> nums(n);
    cout << "Enter the elements in sorted order: ";
    for (int& x : nums) {
        if (!(cin >> x)) {
            cout << "Invalid element" << endl;
            return 1;
        }
    }

    if (!is_sorted(nums.begin(), nums.end())) {
        cout << "Array must be sorted" << endl;
        return 1;
    }

    int target;
    cout << "Enter the target: ";
    if (!(cin >> target)) {
        cout << "Invalid target" << endl;
        return 1;
    }

    Solution obj;
    int index = obj.search(nums, target);
    if (index == -1) cout << "Target not found" << endl;
    else cout << "Target found at index " << index << endl;
    return 0;
}