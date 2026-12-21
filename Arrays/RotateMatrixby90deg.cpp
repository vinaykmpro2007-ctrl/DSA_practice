/*
 * ROTATE IMAGE - rotate an n x n matrix by 90 degrees clockwise
 *
 *      1 2 3            7 4 1
 *      4 5 6   ----->   8 5 2
 *      7 8 9            9 6 3
 *
 * Simple rule: the element at (i, j) moves to (j, n-1-i).
 *
 * ---------------------------------------------------------------
 * APPROACH 1: BRUTE FORCE
 * ---------------------------------------------------------------
 * Make a new matrix. Put each element at its new place (j, n-1-i).
 * Then copy the new matrix back.
 * Time: O(n*n)    Space: O(n*n)  (uses an extra matrix)
 *
 * ---------------------------------------------------------------
 * APPROACH 2: TRANSPOSE + REVERSE  (best and easiest)
 * ---------------------------------------------------------------
 * Step 1: Transpose  (rows become columns)
 *         1 2 3        1 4 7
 *         4 5 6   ->   2 5 8
 *         7 8 9        3 6 9
 * Step 2: Reverse every row
 *         1 4 7        7 4 1
 *         2 5 8   ->   8 5 2
 *         3 6 9        9 6 3
 * Time: O(n*n)    Space: O(1)  (no extra matrix)
 *
 * ---------------------------------------------------------------
 * APPROACH 3: ROTATE LAYER BY LAYER
 * ---------------------------------------------------------------
 * Take the 4 corners of a square ring and move them in a circle:
 * left -> top -> right -> bottom -> left.
 * Do this for every element of every ring, from outside to inside.
 * Time: O(n*n)    Space: O(1)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    // Approach 1: Brute force (extra matrix)
    void rotateBrute(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<vector<int>> rotated(n, vector<int>(n));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                rotated[j][n - 1 - i] = matrix[i][j];
            }
        }
        matrix = rotated;
    }

    // Approach 2: Transpose + Reverse each row
    void rotateOptimal(vector<vector<int>>& matrix) {
        int n = matrix.size();

        // Transpose
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Reverse each row
        for (int i = 0; i < n; i++) {
            reverse(matrix[i].begin(), matrix[i].end());
        }
    }

    // Approach 3: Layer by layer
    void rotateLayers(vector<vector<int>>& matrix) {
        int n = matrix.size();

        for (int i = 0; i < n / 2; i++) {
            for (int j = i; j < n - 1 - i; j++) {
                int temp = matrix[i][j];                                  // save top
                matrix[i][j]                 = matrix[n - 1 - j][i];      // left   -> top
                matrix[n - 1 - j][i]         = matrix[n - 1 - i][n - 1 - j]; // bottom -> left
                matrix[n - 1 - i][n - 1 - j] = matrix[j][n - 1 - i];      // right  -> bottom
                matrix[j][n - 1 - i]         = temp;                      // top    -> right
            }
        }
    }
};

void printMatrix(const vector<vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << "\n";
    }
}

int main() {
    int n;
    cout << "Enter size of the matrix (n x n): ";
    cin >> n;

    vector<vector<int>> original(n, vector<int>(n));
    cout << "Enter the matrix elements:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> original[i][j];
        }
    }

    Solution obj;

    vector<vector<int>> m1 = original;
    vector<vector<int>> m2 = original;
    vector<vector<int>> m3 = original;

    obj.rotateBrute(m1);
    obj.rotateOptimal(m2);
    obj.rotateLayers(m3);

    cout << "\nOriginal matrix:\n";
    printMatrix(original);

    cout << "\nApproach 1 (Brute force):\n";
    printMatrix(m1);

    cout << "\nApproach 2 (Transpose + Reverse):\n";
    printMatrix(m2);

    cout << "\nApproach 3 (Layer by layer):\n";
    printMatrix(m3);

    return 0;
}