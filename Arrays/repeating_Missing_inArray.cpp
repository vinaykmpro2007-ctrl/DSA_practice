#include <bits/stdc++.h>
using namespace std;

// Array of size n has values 1..n. One appears twice, one is missing.
// Every function returns {repeating, missing}.

// 1. Brute force: count each number. Time O(n^2), Space O(1)
pair<int,int> brute(vector<int> a) {
    int n = a.size(), rep = -1, mis = -1;
    for (int i = 1; i <= n; i++) {
        int cnt = 0;
        for (int x : a)
            if (x == i) cnt++;
        if (cnt == 2) rep = i;
        else if (cnt == 0) mis = i;
    }
    return {rep, mis};
}

// 2. Sorting. Time O(n log n), Space O(1) extra (sorts the copy)
pair<int,int> sorting(vector<int> a) {
    sort(a.begin(), a.end());
    int n = a.size(), rep = -1;
    long long diff = 0;  // expected sum - actual sum = missing - repeating
    for (int i = 0; i < n; i++) {
        if (i > 0 && a[i] == a[i-1]) rep = a[i];
        diff += (i + 1) - a[i];
    }
    return {rep, (int)(rep + diff)};
}

// 3. Hashing: frequency array. Time O(n), Space O(n)
pair<int,int> hashing(vector<int> a) {
    int n = a.size(), rep = -1, mis = -1;
    vector<int> freq(n + 1, 0);
    for (int x : a) freq[x]++;
    for (int i = 1; i <= n; i++) {
        if (freq[i] == 2) rep = i;
        else if (freq[i] == 0) mis = i;
    }
    return {rep, mis};
}

// 4. Negative marking. Time O(n), Space O(1) extra (changes the copy)
pair<int,int> marking(vector<int> a) {
    int n = a.size(), rep = -1, mis = -1;
    for (int i = 0; i < n; i++) {
        int idx = abs(a[i]) - 1;
        if (a[idx] < 0) rep = idx + 1;  // seen before
        else a[idx] = -a[idx];
    }
    for (int i = 0; i < n; i++)
        if (a[i] > 0) mis = i + 1;      // never visited
    return {rep, mis};
}

// 5. Maths: sum and sum of squares. Time O(n), Space O(1)
pair<int,int> maths(vector<int> a) {
    long long n = a.size();
    long long d = -(n * (n + 1) / 2);             // becomes x - y
    long long s = -(n * (n + 1) * (2*n + 1) / 6); // becomes x^2 - y^2
    for (int v : a) {
        d += v;
        s += (long long)v * v;
    }
    long long sum = s / d;  // x + y
    long long x = (d + sum) / 2;
    return {(int)x, (int)(x - d)};
}

// 6. XOR. Time O(n), Space O(1)
pair<int,int> xorMethod(vector<int> a) {
    int n = a.size(), xr = 0;
    for (int i = 0; i < n; i++) xr ^= a[i] ^ (i + 1);  // x ^ y

    int bit = xr & -xr;  // a bit where x and y differ
    int one = 0, zero = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] & bit) one ^= a[i];
        else zero ^= a[i];
        if ((i + 1) & bit) one ^= i + 1;
        else zero ^= i + 1;
    }
    // check which of the two is the repeating one
    if (count(a.begin(), a.end(), one) == 2) return {one, zero};
    return {zero, one};
}

int main() {
    int n;
    cout << "Enter size n: ";
    cin >> n;

    vector<int> a(n);
    cout << "Enter " << n << " numbers (1 to n, one repeated): ";
    for (int &x : a) cin >> x;

    string names[] = {"Brute", "Sorting", "Hashing", "Marking", "Maths", "XOR"};
    pair<int,int> (*funcs[])(vector<int>) = {brute, sorting, hashing, marking, maths, xorMethod};

    for (int i = 0; i < 6; i++) {
        pair<int,int> p = funcs[i](a);
        cout << names[i] << ": Repeating = " << p.first << ", Missing = " << p.second << endl;
    }
    return 0;
}