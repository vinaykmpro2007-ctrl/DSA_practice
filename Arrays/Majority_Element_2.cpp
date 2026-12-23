#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <climits>
using namespace std;
// Approach	        Time	        Extra space
// Brute force	    O(n²)	        O(1)
// Sorting	        O(n log n)	    O(n) for the copy
// Hashing	        O(n) average	O(n)
// Boyer-Moore	    O(n)	        O(1)
// 1. Brute force: count every element

vector<int> brute(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans;
    for (int i = 0; i < n; i++) {
        if (!ans.empty() && ans[0] == nums[i]) continue;
        int cnt = 0;
        for (int j = 0; j < n; j++)
            if (nums[j] == nums[i]) cnt++;
        if (cnt > n / 3) ans.push_back(nums[i]);
        if (ans.size() == 2) break;
    }
    return ans;
}

// 2. Sorting: equal elements become adjacent
vector<int> sorting(vector<int> nums) {   // copy, so input stays unchanged
    int n = nums.size();
    vector<int> ans;
    sort(nums.begin(), nums.end());
    for (int i = 0, j = 0; i < n; i = j) {
        while (j < n && nums[j] == nums[i]) j++;
        if (j - i > n / 3) ans.push_back(nums[i]);
    }
    return ans;
}

// 3. Hashing: store frequencies in a map
vector<int> hashing(vector<int>& nums) {
    unordered_map<int, int> freq;
    vector<int> ans;
    int mini = nums.size() / 3 + 1;
    for (int x : nums)
        if (++freq[x] == mini) ans.push_back(x);
    return ans;
}

// 4. Boyer-Moore: at most 2 elements can exceed n/3
vector<int> optimal(vector<int>& nums) {
    int cnt1 = 0, cnt2 = 0, ele1 = INT_MIN, ele2 = INT_MIN;
    for (int x : nums) {
        if (cnt1 == 0 && x != ele2) { cnt1 = 1; ele1 = x; }
        else if (cnt2 == 0 && x != ele1) { cnt2 = 1; ele2 = x; }
        else if (x == ele1) cnt1++;
        else if (x == ele2) cnt2++;
        else { cnt1--; cnt2--; }
    }
    cnt1 = cnt2 = 0;   // verify candidates
    for (int x : nums) {
        if (x == ele1) cnt1++;
        else if (x == ele2) cnt2++;
    }
    vector<int> ans;
    int n = nums.size();
    if (cnt1 > n / 3) ans.push_back(ele1);
    if (cnt2 > n / 3) ans.push_back(ele2);
    return ans;
}

void print(const string& name, const vector<int>& ans) {
    cout << name << ": ";
    if (ans.empty()) cout << "none";
    for (int x : ans) cout << x << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    vector<int> nums(n);
    cout << "Enter the elements: ";
    for (int& x : nums) cin >> x;

    print("Brute", brute(nums));
    print("Sorting", sorting(nums));
    print("Hashing", hashing(nums));
    print("Optimal", optimal(nums));
    return 0;
}