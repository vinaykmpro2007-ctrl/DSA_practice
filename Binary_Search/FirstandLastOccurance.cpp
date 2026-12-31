#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// 1. First and last occurrence
int findOccurrence(const vector<int>& a, int x, bool first) {
    int low = 0, high = (int)a.size() - 1, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] == x) {
            ans = mid;
            if (first) high = mid - 1;
            else low = mid + 1;
        } else if (a[mid] > x) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

vector<int> rangeOccurrence(const vector<int>& a, int x) {
    return {findOccurrence(a, x, true), findOccurrence(a, x, false)};
}

// 2. Manual lower and upper bound
int lowerB(const vector<int>& a, int x) {
    int low = 0, high = a.size();
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] >= x) high = mid;
        else low = mid + 1;
    }
    return low;
}

int upperB(const vector<int>& a, int x) {
    int low = 0, high = a.size();
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] > x) high = mid;
        else low = mid + 1;
    }
    return low;
}

vector<int> rangeBounds(const vector<int>& a, int x) {
    int lb = lowerB(a, x);
    if (lb == (int)a.size() || a[lb] != x) return {-1, -1};
    return {lb, upperB(a, x) - 1};
}

// 3. STL
vector<int> rangeSTL(const vector<int>& a, int x) {
    int lb = lower_bound(a.begin(), a.end(), x) - a.begin();
    if (lb == (int)a.size() || a[lb] != x) return {-1, -1};
    int ub = upper_bound(a.begin(), a.end(), x) - a.begin();
    return {lb, ub - 1};
}

void print(const vector<int>& r) {
    cout << r[0] << ' ' << r[1] << '\n';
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

    print(rangeOccurrence(a, x));
    print(rangeBounds(a, x));
    print(rangeSTL(a, x));
}