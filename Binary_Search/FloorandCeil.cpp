#include <iostream>
#include <vector>
using namespace std;
// TC=O(logn) for each
// SC=O(1)

// Index of floor, or -1 if none
int floorIndex(const vector<int>& a, int x) {
    int low = 0, high = (int)a.size() - 1, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= x) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

// Index of ceil, or -1 if none
int ceilIndex(const vector<int>& a, int x) {
    int low = 0, high = (int)a.size() - 1, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] >= x) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

int main() {
    int n;
    cout << "Enter size: ";
    if (!(cin >> n) || n < 0) return 1;

    vector<int> a(n);
    cout << "Enter sorted elements: ";
    for (int& v : a) cin >> v;

    int x;
    cout << "Enter target: ";
    cin >> x;

    int f = floorIndex(a, x);
    int c = ceilIndex(a, x);

    if (f == -1) cout << "Floor: none\n";
    else cout << "Floor: " << a[f] << '\n';

    if (c == -1) cout << "Ceil: none\n";
    else cout << "Ceil: " << a[c] << '\n';
}