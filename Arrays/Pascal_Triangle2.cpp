// LeetCode 119 - Pascal's Triangle II: return row rowIndex (0-33)
// On LeetCode, submit one class only, renamed to Solution.
#include <iostream>
#include <vector>
using namespace std;

// Approach 1: compute every element as nCr
// TC: O(n^2), extra SC: O(1)
class BruteForce {
    int nCr(int n, int r) {
        long long res = 1;
        for (int i = 0; i < r; i++) res = res * (n - i) / (i + 1);
        return res;
    }
public:
    vector<int> getRow(int rowIndex) {
        vector<int> row;
        for (int col = 0; col <= rowIndex; col++) row.push_back(nCr(rowIndex, col));
        return row;
    }
};

// Approach 2: build row by row, keeping only the previous row
// TC: O(n^2), extra SC: O(n)
class PreviousRow {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> previous = {1};
        for (int i = 1; i <= rowIndex; i++) {
            vector<int> current(i + 1, 1);
            for (int col = 1; col < i; col++)
                current[col] = previous[col - 1] + previous[col];
            previous = current;
        }
        return previous;
    }
};

// Approach 3: update one array from right to left
// TC: O(n^2), extra SC: O(1)
class InPlace {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> row(rowIndex + 1, 0);
        row[0] = 1;
        for (int i = 1; i <= rowIndex; i++)
            for (int col = i; col > 0; col--) row[col] += row[col - 1];
        return row;
    }
};

// Approach 4 (optimal): next = previous * (rowIndex - col + 1) / col
// TC: O(n), extra SC: O(1)
class RowFormula {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> row = {1};
        long long ans = 1;
        for (int col = 1; col <= rowIndex; col++) {
            ans = ans * (rowIndex - col + 1) / col;
            row.push_back(ans);
        }
        return row;
    }
};

void print(const vector<int>& row) {
    for (int value : row) cout << value << " ";
    cout << endl;
}

int main() {
    int rowIndex;
    cout << "Enter rowIndex (0-33): ";
    if (!(cin >> rowIndex) || rowIndex < 0 || rowIndex > 33) {
        cout << "Invalid input." << endl;
        return 1;
    }
    cout << "\nBrute force:  ";
    print(BruteForce().getRow(rowIndex));
    cout << "Previous row: ";
    print(PreviousRow().getRow(rowIndex));
    cout << "In place:     ";
    print(InPlace().getRow(rowIndex));
    cout << "Row formula:  ";
    print(RowFormula().getRow(rowIndex));
    return 0;
}