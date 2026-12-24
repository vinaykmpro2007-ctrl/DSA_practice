#include <iostream>
using namespace std;

// 1. Brute force: check every number below num
// TC: O(n), SC: O(1)
bool bruteForce(int num) {
    long long sum = 0;
    for (int i = 1; i < num; i++)
        if (num % i == 0)
            sum += i;
    return num > 1 && sum == num;
}

// 2. Half loop: no proper divisor is larger than num/2
// TC: O(n/2) = O(n), SC: O(1)
bool halfLoop(int num) {
    long long sum = 0;
    for (int i = 1; i <= num / 2; i++)
        if (num % i == 0)
            sum += i;
    return num > 1 && sum == num;
}

// 3. Square root: divisors come in pairs
// TC: O(√n), SC: O(1)
bool squareRoot(int num) {
    long long sum = 1;
    for (int i = 2; i <= num / i; i++) {
        if (num % i == 0) {
            sum += i;
            if (i != num / i)
                sum += num / i;
        }
    }
    return num > 1 && sum == num;
}

// 4. Lookup: only five perfect numbers fit in an int
// TC: O(1), SC: O(1)
bool lookup(int num) {
    return num == 6 || num == 28 || num == 496 ||
           num == 8128 || num == 33550336;
}

int main() {
    int num;
    cout << "Enter a number: ";
    if (!(cin >> num)) {
        cout << "Invalid input" << endl;
        return 1;
    }

    cout << boolalpha;
    cout << "Brute force: " << bruteForce(num) << endl;
    cout << "Half loop:   " << halfLoop(num) << endl;
    cout << "Square root: " << squareRoot(num) << endl;
    cout << "Lookup:      " << lookup(num) << endl;
    return 0;
}