/*
 * SPIRAL MATRIX - print the matrix elements in spiral order
 *
 *      1  2  3  4
 *      5  6  7  8        Output: 1 2 3 4 8 12 11 10 9 5 6 7
 *      9 10 11 12
 *
 * IDEA
 * Keep 4 boundaries: top, bottom, left, right.
 * Walk along the outer edge in 4 steps, then shrink the boundaries
 * and repeat for the inner part, until the boundaries cross.
 *
 *   Step 1: left  -> right  along the top row     then top++
 *   Step 2: top   -> bottom along the right column then right--
 *   Step 3: right -> left   along the bottom row   then bottom--
 *   Step 4: bottom-> top    along the left column  then left++
 *
 * WHY THE TWO "if" CHECKS?
 * After step 1 and step 2 the boundaries have moved. If only one row
 * (or one column) is left, steps 3 and 4 would visit the same elements
 * again. The checks (top <= bottom) and (left <= right) stop that.
 *
 * Time: O(n*m)  - every element is visited once
 * Space: O(1)   - extra space only for the answer
 *
 * HOW INPUT IS TAKEN (in main)
 * 1. First enter the number of rows (n) and columns (m).
 * 2. Then enter n*m elements, row by row.
 *
 * Sample input:          Sample output:
 *   3 4                    Spiral order: 1 2 3 4 8 12 11 10 9 5 6 7
 *   1 2 3 4
 *   5 6 7 8
 *   9 10 11 12
 */

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int n = matrix.size();      // number of rows
        int m = matrix[0].size();   // number of columns
        vector<int> ans;

        int left = 0, top = 0, right = m - 1, bottom = n - 1;

        while (left <= right && top <= bottom) {
            // Step 1: top row, left to right
            for (int i = left; i <= right; i++) {
                ans.push_back(matrix[top][i]);
            }
            top++;

            // Step 2: right column, top to bottom
            for (int i = top; i <= bottom; i++) {
                ans.push_back(matrix[i][right]);
            }
            right--;

            // Step 3: bottom row, right to left (only if a row is left)
            if (top <= bottom) {
                for (int i = right; i >= left; i--) {
                    ans.push_back(matrix[bottom][i]);
                }
                bottom--;
            }

            // Step 4: left column, bottom to top (only if a column is left)
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    ans.push_back(matrix[i][left]);
                }
                left++;
            }
        }
        return ans;
    }
};

int main() {
    // Input: read rows and columns
    int n, m;
    cout << "Enter rows and columns: ";
    cin >> n >> m;

    // Input: read the matrix, row by row
    vector<vector<int>> matrix(n, vector<int>(m));
    cout << "Enter the matrix elements:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
        }
    }

    // Call the solution and print the answer
    Solution obj;
    vector<int> result = obj.spiralOrder(matrix);

    cout << "Spiral order: ";
    for (int x : result) {
        cout << x << " ";
    }
    cout << endl;

    return 0;
}