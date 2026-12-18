// Leaders in an Array - all approaches
// An element is a LEADER if it is strictly greater than every element
// to its right. The last element is always a leader.
//
//   Approach 1 - Brute force : for each element, scan everything on its right
//   Approach 2 - Optimal     : traverse from the right, keep the running max
//
// Example: [10, 22, 12, 3, 0, 6]  ->  leaders are 22, 12, 6

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// ---------------------------------------------------------------
// Approach 1: Brute force
// Idea : For every index i, check all elements j > i. If none of them
//        is greater than or equal to nums[i], then nums[i] is a leader.
// Time : O(n^2)    Space: O(1) extra (besides the answer)
// ---------------------------------------------------------------
vector<int> bruteForce(const vector<int>& nums) {
    int n = nums.size();
    vector<int> ans;
    for (int i = 0; i < n; i++) {
        bool leader = true;
        for (int j = i + 1; j < n; j++) {
            if (nums[j] >= nums[i]) {   // someone on the right is as big or bigger
                leader = false;
                break;
            }
        }
        if (leader) ans.push_back(nums[i]);
    }
    return ans;   // already in left-to-right order
}

// ---------------------------------------------------------------
// Approach 2: Optimal (right to left)
// Idea : The last element is always a leader. Walk from right to left
//        and remember the maximum seen so far (maxRight). If nums[i] is
//        greater than maxRight, it is a leader and maxRight is updated.
//        This finds leaders in right-to-left order, so reverse at the
//        end if you want the original (left-to-right) order.
// Time : O(n)    Space: O(1) extra (besides the answer)
// ---------------------------------------------------------------
vector<int> optimal(const vector<int>& nums) {
    int n = nums.size();
    vector<int> ans;
    int maxRight = INT_MIN;
    for (int i = n - 1; i >= 0; i--) {
        if (nums[i] > maxRight) {
            ans.push_back(nums[i]);
            maxRight = nums[i];
        }
    }
    reverse(ans.begin(), ans.end());   // restore left-to-right order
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
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++) cin >> nums[i];

    cout << "\n";
    printVec("Approach 1 (Brute force) : ", bruteForce(nums));
    printVec("Approach 2 (Optimal)     : ", optimal(nums));

    return 0;
}