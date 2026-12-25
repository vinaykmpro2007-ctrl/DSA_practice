#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <string>
using namespace std;

// n = array size, m = number of unique quadruplets

// 1. Brute force
// TC: O(n^4 log m), SC: O(m)
vector<vector<int>> bruteForce(vector<int> nums, int target) {
    int n = nums.size();
    set<vector<int>> st;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                for (int l = k + 1; l < n; l++) {
                    long long sum = (long long)nums[i] + nums[j] + nums[k] + nums[l];
                    if (sum == target) {
                        vector<int> q = {nums[i], nums[j], nums[k], nums[l]};
                        sort(q.begin(), q.end());
                        st.insert(q);
                    }
                }
            }
        }
    }
    return vector<vector<int>>(st.begin(), st.end());
}

// 2. Hashing
// TC: O(n^3 log(nm)), SC: O(n + m)
vector<vector<int>> hashing(vector<int> nums, int target) {
    int n = nums.size();
    set<vector<int>> st;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            set<long long> seen;
            for (int k = j + 1; k < n; k++) {
                long long fourth = target - ((long long)nums[i] + nums[j] + nums[k]);
                if (seen.count(fourth)) {
                    vector<int> q = {nums[i], nums[j], nums[k], (int)fourth};
                    sort(q.begin(), q.end());
                    st.insert(q);
                }
                seen.insert(nums[k]);
            }
        }
    }
    return vector<vector<int>>(st.begin(), st.end());
}

// 3. Optimal (sort + two pointers)
// TC: O(n^3), SC: O(log n) for sorting, excluding output
vector<vector<int>> optimal(vector<int> nums, int target) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> ans;
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        for (int j = i + 1; j < n; j++) {
            if (j > i + 1 && nums[j] == nums[j - 1]) continue;
            int k = j + 1, l = n - 1;
            while (k < l) {
                long long sum = (long long)nums[i] + nums[j] + nums[k] + nums[l];
                if (sum < target) k++;
                else if (sum > target) l--;
                else {
                    ans.push_back({nums[i], nums[j], nums[k], nums[l]});
                    k++;
                    l--;
                    while (k < l && nums[k] == nums[k - 1]) k++;
                    while (k < l && nums[l] == nums[l + 1]) l--;
                }
            }
        }
    }
    return ans;
}

void print(const string& name, const vector<vector<int>>& res) {
    cout << name << ": ";
    if (res.empty()) cout << "No quadruplets found";
    for (const auto& q : res)
        cout << "[" << q[0] << "," << q[1] << "," << q[2] << "," << q[3] << "] ";
    cout << endl;
}

int main() {
    int n, target;

    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) cin >> nums[i];

    cout << "Enter the target: ";
    cin >> target;

    print("Brute force", bruteForce(nums, target));
    print("Hashing    ", hashing(nums, target));
    print("Optimal    ", optimal(nums, target));
    return 0;
}