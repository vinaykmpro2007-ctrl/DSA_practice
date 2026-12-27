// LC 1752: Check if Array Is Sorted and Rotated
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Approach 1: try every rotation
// Time: O(n^2), Space: O(1)
bool checkBrute(const vector<int>& nums) {
    int n = nums.size();
    for (int start = 0; start < n; start++) {
        bool sorted = true;
        for (int i = 0; i < n - 1; i++) {
            if (nums[(start + i) % n] > nums[(start + i + 1) % n]) {
                sorted = false;
                break;
            }
        }
        if (sorted) return true;
    }
    return false;
}

// Approach 2: sort a copy, then match it against each rotation
// Time: O(n^2), Space: O(n)
bool checkSort(const vector<int>& nums) {
    int n = nums.size();
    vector<int> s = nums;
    sort(s.begin(), s.end());

    for (int shift = 0; shift < n; shift++) {
        int i = 0;
        while (i < n && nums[(shift + i) % n] == s[i])
            i++;
        if (i == n) return true;
    }
    return false;
}

// Approach 3 (optimal): at most one drop in the circular array
// Time: O(n), Space: O(1)
bool checkOptimal(const vector<int>& nums) {
    int drops = 0, n = nums.size();
    for (int i = 0; i < n; i++) {
        if (nums[i] > nums[(i + 1) % n])
            drops++;
    }
    return drops <= 1;
}

int main() {
    int n;
    cout << "Enter size: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> nums[i];

    cout << boolalpha;
    cout << "Brute force : " << checkBrute(nums) << endl;
    cout << "Sorting     : " << checkSort(nums) << endl;
    cout << "Optimal     : " << checkOptimal(nums) << endl;
    return 0;
}