#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <string>
using namespace std;
// 1. Brute force: O(n^3 log m)
vector<vector<int>> bruteForce(vector<int> nums) {
    int n = nums.size();
    set<vector<int>> st;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                if (nums[i] + nums[j] + nums[k] == 0) {
                    vector<int> t = {nums[i], nums[j], nums[k]};
                    sort(t.begin(), t.end());
                    st.insert(t);
                }
            }
        }
    }
    return vector<vector<int>>(st.begin(), st.end());
}

// 2. Hashing: O(n^2 log(nm))
vector<vector<int>> hashing(vector<int> nums) {
    int n = nums.size();
    set<vector<int>> st;
    for (int i = 0; i < n; i++) {
        set<int> seen;
        for (int j = i + 1; j < n; j++) {
            int third = -(nums[i] + nums[j]);
            if (seen.count(third)) {
                vector<int> t = {nums[i], nums[j], third};
                sort(t.begin(), t.end());
                st.insert(t);
            }
            seen.insert(nums[j]);
        }
    }
    return vector<vector<int>>(st.begin(), st.end());
}

// 3. Two pointers (optimal): O(n^2)
vector<vector<int>> twoPointers(vector<int> nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> ans;
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        int j = i + 1, k = n - 1;
        while (j < k) {
            int sum = nums[i] + nums[j] + nums[k];
            if (sum < 0) j++;
            else if (sum > 0) k--;
            else {
                ans.push_back({nums[i], nums[j], nums[k]});
                j++;
                k--;
                while (j < k && nums[j] == nums[j - 1]) j++;
                while (j < k && nums[k] == nums[k + 1]) k--;
            }
        }
    }
    return ans;
}

void print(const string& name, const vector<vector<int>>& res) {
    cout << name << ": ";
    if (res.empty()) cout << "No triplets found";
    for (const auto& t : res)
        cout << "[" << t[0] << "," << t[1] << "," << t[2] << "] ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    print("Brute force ", bruteForce(nums));
    print("Hashing     ", hashing(nums));
    print("Two pointers", twoPointers(nums));
    return 0;
}