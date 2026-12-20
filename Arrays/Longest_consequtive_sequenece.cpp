#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <climits>
using namespace std;

// Helper for the brute force: linear search
bool linearSearch(vector<int>& a, int num) {
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] == num) return true;
    }
    return false;
}

// ---------- Approach 1: Brute force ----------
int longestBrute(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    int longest = 1;

    for (int i = 0; i < n; i++) {
        int x = nums[i];
        int cnt = 1;
        // keep looking for x+1, x+2, ... in the array
        while (linearSearch(nums, x + 1)) {
            x++;
            cnt++;
        }
        longest = max(longest, cnt);
    }
    return longest;
}

// ---------- Approach 2: Better (sorting) ----------
int longestBetter(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    sort(nums.begin(), nums.end());

    int longest = 1;
    int cnt = 0;
    int lastSmaller = INT_MIN;

    for (int i = 0; i < n; i++) {
        if (nums[i] - 1 == lastSmaller) {
            // continues the current sequence
            cnt++;
            lastSmaller = nums[i];
        } else if (nums[i] != lastSmaller) {
            // new sequence starts (duplicates are skipped)
            cnt = 1;
            lastSmaller = nums[i];
        }
        longest = max(longest, cnt);
    }
    return longest;
}

// ---------- Approach 3: Optimal (unordered_set) ----------
int longestOptimal(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    unordered_set<int> st(nums.begin(), nums.end());
    int longest = 1;

    for (int it : st) {
        // only start counting if 'it' is the first element of a sequence
        if (st.find(it - 1) == st.end()) {
            int cnt = 1;
            int x = it;
            while (st.find(x + 1) != st.end()) {
                x++;
                cnt++;
            }
            longest = max(longest, cnt);
        }
    }
    return longest;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) cin >> nums[i];

    // pass copies since the sorting approach modifies the array
    vector<int> a = nums, b = nums, c = nums;

    cout << "Brute force : " << longestBrute(a) << endl;
    cout << "Better      : " << longestBetter(b) << endl;
    cout << "Optimal     : " << longestOptimal(c) << endl;
    return 0;
}