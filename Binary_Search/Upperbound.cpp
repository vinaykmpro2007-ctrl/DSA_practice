#include <algorithm>
#include <iostream>
#include <vector>
// TC=O(logn)
// SC=O(1)
// Binary search: index of the first element > x, or a.size() if none
int upperBoundTraditional(const std::vector<int>& a, int x) {
    int low = 0, high = a.size();
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= x)
            low = mid + 1;
        else
            high = mid;
    }
    return low;
}

int upperBoundSTL(const std::vector<int>& a, int x) {
    return std::upper_bound(a.begin(), a.end(), x) - a.begin();
}

int main() {
    int n;
    std::cout << "Enter size: ";
    if (!(std::cin >> n) || n < 0) return 1;

    std::vector<int> a(n);
    std::cout << "Enter sorted elements: ";
    for (int& v : a) std::cin >> v;

    int x;
    std::cout << "Enter target: ";
    std::cin >> x;

    std::cout << "Traditional: " << upperBoundTraditional(a, x) << '\n';
    std::cout << "STL: " << upperBoundSTL(a, x) << '\n';
}