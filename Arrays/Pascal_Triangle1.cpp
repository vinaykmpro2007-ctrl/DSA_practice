// Element of Pascal's Triangle at (row, col) = C(row, col)
// row and col start at 0; 0 <= col <= row <= 33
#include <iostream>
#include <vector>
using namespace std;

// Approach 1: recursion (very slow for large rows)
// TC: O(C(row, col)), SC: O(row) stack
int recursive(int row, int col) {
    if (col == 0 || col == row) return 1;
    return recursive(row - 1, col - 1) + recursive(row - 1, col);
}

// Approach 2: recursion with memoization
// TC: O(row * col), SC: O(row * col)
int solve(int row, int col, vector<vector<int>>& dp) {
    if (col == 0 || col == row) return 1;
    if (dp[row][col] != 0) return dp[row][col];
    return dp[row][col] = solve(row - 1, col - 1, dp) + solve(row - 1, col, dp);
}

int memoization(int row, int col) {
    vector<vector<int>> dp(row + 1, vector<int>(col + 1, 0));
    return solve(row, col, dp);
}

// Approach 3: one array, updated from right to left
// TC: O(row * col), SC: O(col)
int tabulation(int row, int col) {
    vector<int> dp(col + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= row; i++)
        for (int j = min(i, col); j > 0; j--) dp[j] += dp[j - 1];
    return dp[col];
}

// Approach 4 (optimal): nCr formula
// TC: O(min(col, row - col)), SC: O(1)
int formula(int row, int col) {
    if (col > row - col) col = row - col;
    long long ans = 1;
    for (int i = 0; i < col; i++) ans = ans * (row - i) / (i + 1);
    return ans;
}

int main() {
    int row, col;
    cout << "Enter row (0-33): ";
    if (!(cin >> row) || row < 0 || row > 33) {
        cout << "Invalid row." << endl;
        return 1;
    }
    cout << "Enter column (0-" << row << "): ";
    if (!(cin >> col) || col < 0 || col > row) {
        cout << "Invalid column." << endl;
        return 1;
    }
    // recursion is limited to small rows to avoid a long wait
    if (row <= 25) cout << "\nRecursion:   " << recursive(row, col);
    else cout << "\nRecursion:   skipped (too slow)";
    cout << "\nMemoization: " << memoization(row, col);
    cout << "\nTabulation:  " << tabulation(row, col);
    cout << "\nFormula:     " << formula(row, col) << endl;
    return 0;
}