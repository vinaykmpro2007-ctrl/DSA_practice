
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:

    // 1. BRUTE FORCE APPROACH TC=O(n*2) sc=O(1)
    int majorityElementBrute(vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            int cnt = 0;

            for (int j = 0; j < n; j++) {
                if (nums[i] == nums[j]) {
                    cnt++;
                }
            }

            if (cnt > n / 2) {
                return nums[i];
            }
        }

        return -1;
    }

    // 2. BETTER APPROACH - HASHING TC=O(2n) sc=O(n)
    int majorityElementBetter(vector<int>& nums) {
        int n = nums.size();

        unordered_map<int, int> mp;

        for (int i = 0; i < n; i++) {
            mp[nums[i]]++;
        }

        for (auto it : mp) {
            if (it.second > n / 2) {
                return it.first;
            }
        }

        return -1;
    }

    // 3. OPTIMAL APPROACH - BOYER MOORE VOTING tc=O(n) sc=O(1)
    int majorityElementOptimal(vector<int>& nums) {
        int cnt = 0;
        int ele = nums[0];

        for (int i = 0; i < nums.size(); i++) {

            if (cnt == 0) {
                ele = nums[i];
                cnt = 1;
            }

            else if (nums[i] == ele) {
                cnt++;
            }

            else {
                cnt--;
            }
        }

        return ele;
    }
};

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);

    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution obj;

    cout << "Brute Force: "
         << obj.majorityElementBrute(nums) << endl;

    cout << "Better: "
         << obj.majorityElementBetter(nums) << endl;

    cout << "Optimal: "
         << obj.majorityElementOptimal(nums) << endl;

    return 0;
}