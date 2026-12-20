/*
 * SET MATRIX ZEROES
 * If a cell is 0, set its whole row and column to 0 (in place).
 *
 * 1. Brute   : O(m*n*(m+n)) time, O(1) space
 * 2. Better  : O(m*n) time,       O(m+n) space
 * 3. Optimal : O(m*n) time,       O(1) space
 */

#include <iostream>
#include <vector>
using namespace std;


// APPROACH 1: BRUTE FORCE
// On finding a 0, mark the non-zero cells of its row and column as -1
// (placeholder, so new zeros aren't mistaken for original ones).
// Finally turn every -1 into 0. Breaks if real -1 values exist.
class Brute {
    void markRow(vector<vector<int>>& a, int i, int n) {
        for (int j = 0; j < n; j++)
            if (a[i][j] != 0) a[i][j] = -1;
    }
    void markCol(vector<vector<int>>& a, int j, int m) {
        for (int i = 0; i < m; i++)
            if (a[i][j] != 0) a[i][j] = -1;
    }

public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == 0) {
                    markRow(matrix, i, n);
                    markCol(matrix, j, m);
                }

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == -1) matrix[i][j] = 0;
    }
};


// APPROACH 2: BETTER
// Record zero-containing rows and columns in two arrays,
// then zero every cell whose row or column is flagged.
class Better {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> row(m, 0), col(n, 0);

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == 0) {
                    row[i] = 1;
                    col[j] = 1;
                }

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (row[i] || col[j]) matrix[i][j] = 0;
    }
};


// APPROACH 3: OPTIMAL
// Use the first row and first column as the row[]/col[] arrays.
// matrix[0][0] is shared, so it marks row 0; col0 marks column 0.
// Process the first row/column LAST, or the markers get destroyed.
class Optimal {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size();      // rows
        int n = matrix[0].size();   // columns
        int col0 = 1;               // 0 means column 0 must be zeroed

        // 1. Mark
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0;
                    if (j != 0) matrix[0][j] = 0;
                    else col0 = 0;
                }
            }
        }

        // 2. Zero inner cells
        for (int i = 1; i < m; i++)
            for (int j = 1; j < n; j++)
                if (matrix[i][0] == 0 || matrix[0][j] == 0)
                    matrix[i][j] = 0;

        // 3. First row
        if (matrix[0][0] == 0)
            for (int j = 0; j < n; j++) matrix[0][j] = 0;

        // 4. First column
        if (col0 == 0)
            for (int i = 0; i < m; i++) matrix[i][0] = 0;
    }
};


void printMatrix(const vector<vector<int>>& a) {
    for (const auto& row : a) {
        for (int x : row) cout << x << " ";
        cout << "\n";
    }
}

int main() {
    int m, n;
    cout << "Enter rows and columns: ";
    cin >> m >> n;

    vector<vector<int>> original(m, vector<int>(n));
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> original[i][j];

    vector<vector<int>> a = original, b = original, c = original;
    Brute().setZeroes(a);
    Better().setZeroes(b);
    Optimal().setZeroes(c);

    cout << "\nBrute:\n";   printMatrix(a);
    cout << "\nBetter:\n";  printMatrix(b);
    cout << "\nOptimal:\n"; printMatrix(c);
    return 0;
}