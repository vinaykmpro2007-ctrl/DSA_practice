// LeetCode 118 - Pascal's Triangle: return the first numRows rows (1-30)
// On LeetCode, submit one class only, renamed to Solution.
#include <iostream>
#include <vector>
using namespace std;

// Approach 1: compute every element as nCr
// TC: O(n^3), extra SC: O(1)
class BruteForce {
    int nCr(int n, int r) {
        long long res = 1;
        for (int i = 0; i < r; i++) res = res * (n - i) / (i + 1);
        return res;
    }
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> pascal;
        for (int row = 0; row < numRows; row++) {
            vector<int> current;
            for (int col = 0; col <= row; col++) current.push_back(nCr(row, col));
            pascal.push_back(current);
        }
        return pascal;
    }
};

// Approach 2: add the two elements above
// TC: O(n^2), extra SC: O(1)
class DynamicProgramming {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> pascal;
        for (int row = 0; row < numRows; row++) {
            vector<int> current(row + 1, 1);
            for (int col = 1; col < row; col++)
                current[col] = pascal[row - 1][col - 1] + pascal[row - 1][col];
            pascal.push_back(current);
        }
        return pascal;
    }
};

// Approach 3 (optimal): next = previous * (row - col + 1) / col
// TC: O(n^2), extra SC: O(1)
class RowFormula {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> pascal;
        for (int row = 0; row < numRows; row++) {
            vector<int> current = {1};
            long long ans = 1;
            for (int col = 1; col <= row; col++) {
                ans = ans * (row - col + 1) / col;
                current.push_back(ans);
            }
            pascal.push_back(current);
        }
        return pascal;
    }
};

void print(const vector<vector<int>>& pascal) {
    for (const auto& row : pascal) {
        for (int value : row) cout << value << " ";
        cout << endl;
    }
}

int main() {
    int numRows;
    cout << "Enter numRows (1-30): ";
    if (!(cin >> numRows) || numRows < 1 || numRows > 30) {
        cout << "Invalid input." << endl;
        return 1;
    }
    cout << "\nBrute force:\n";
    print(BruteForce().generate(numRows));
    cout << "\nDynamic programming:\n";
    print(DynamicProgramming().generate(numRows));
    cout << "\nRow formula:\n";
    print(RowFormula().generate(numRows));
    return 0;
}
