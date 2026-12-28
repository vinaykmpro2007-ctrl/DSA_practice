#include <bits/stdc++.h>
using namespace std;

// Approach 1: Brute force (as in your screenshot)
// Time: O(n log n) + O(2n), Space: O(n) for the answer
vector<vector<int>> mergeBrute(vector<vector<int>> arr) {
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<vector<int>> ans;
    for (int i = 0; i < n; i++) {
        int start = arr[i][0];
        int end = arr[i][1];
        // already covered by the last merged interval
        if (!ans.empty() && end <= ans.back()[1]) continue;
        for (int j = i + 1; j < n; j++) {
            if (arr[j][0] <= end) end = max(end, arr[j][1]);
            else break;
        }
        ans.push_back({start, end});
    }
    return ans;
}

// Approach 2: Optimal (single pass)
// Time: O(n log n), Space: O(n) for the answer
vector<vector<int>> mergeOptimal(vector<vector<int>> arr) {
    sort(arr.begin(), arr.end());
    vector<vector<int>> ans;
    for (auto &it : arr) {
        // no overlap: start a new interval
        if (ans.empty() || it[0] > ans.back()[1]) ans.push_back(it);
        // overlap: extend the last one
        else ans.back()[1] = max(ans.back()[1], it[1]);
    }
    return ans;
}

void print(const vector<vector<int>> &v) {
    for (auto &it : v) cout << "{" << it[0] << ", " << it[1] << "} ";
    cout << endl;
}

int main() {
    vector<vector<int>> arr = {{1,3}, {2,4}, {3,5}, {6,7}};
    print(mergeBrute(arr));    // {1, 5} {6, 7}
    print(mergeOptimal(arr));  // {1, 5} {6, 7}
}