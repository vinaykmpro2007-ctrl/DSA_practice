// Find the number that appears once (every other number appears twice)
// Approaches: Brute force, Better (hashing), Optimal (XOR)

#include<bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------
// 1) BRUTE FORCE
// Idea : for every element, count how many times it appears by scanning the
//        whole array. The element whose count is 1 is the answer.
// Time : O(n * n)  (for each of n elements we scan n elements)
// Space: O(1)      (no extra memory)
// Reason: simple, but too slow for large n.
// ---------------------------------------------------------------
int bruteForce(int a[], int n){
    for(int i = 0; i < n; i++){
        int cnt = 0;
        for(int j = 0; j < n; j++){
            if(a[j] == a[i])
                cnt++;
        }
        if(cnt == 1)
            return a[i];
    }
    return -1;
}

// ---------------------------------------------------------------
// 2) BETTER (hashing with an array)
// Idea : first pass  -> store the frequency of every number in a hash array.
//        second pass -> the number whose frequency is 1 is the answer.
// Time : O(n) + O(n) = O(2n)  (O(n) average with a map: O(n log n) for
//        std::map, O(n) average for unordered_map)
// Space: O(max element + 1)   (hash array size depends on the largest value)
// Reason: faster than brute force because we count every number only once
//         instead of rescanning the array. Drawback: extra space, and an array
//         hash only works for non-negative numbers that are not huge. For
//         negative or very large values use map / unordered_map instead.
// ---------------------------------------------------------------
int better(int a[], int n){
    int mx = a[0];
    for(int i = 1; i < n; i++)
        mx = max(mx, a[i]);

    int hashs[mx + 1];
    for(int i = 0; i <= mx; i++)       // set all frequencies to 0
        hashs[i] = 0;

    for(int i = 0; i < n; i++)         // count frequency of each number
        hashs[a[i]]++;

    for(int i = 0; i < n; i++){        // find the number with frequency 1
        if(hashs[a[i]] == 1)
            return a[i];
    }
    return -1;
}

// ---------------------------------------------------------------
// 3) OPTIMAL (XOR)
// Idea : XOR has two properties:
//          a ^ a = 0   (same numbers cancel each other)
//          a ^ 0 = a
//        XOR of all elements: every number that appears twice cancels out
//        and only the single number is left.
// Time : O(n)  (one pass)
// Space: O(1)  (just one variable)
// Reason: best of both, linear time and no extra memory. Works for negative
//         numbers too.
// ---------------------------------------------------------------
int optimal(int a[], int n){
    int xorr = 0;
    for(int i = 0; i < n; i++)
        xorr = xorr ^ a[i];
    return xorr;
}

int main(){
    int n;
    cout << "Enter the size of array: ";
    cin >> n;
    int a[n];
    cout << "Enter the elements of array: ";
    for(int i = 0; i < n; i++) cin >> a[i];

    cout << "Brute force : " << bruteForce(a, n) << endl;
    cout << "Better      : " << better(a, n) << endl;
    cout << "Optimal     : " << optimal(a, n) << endl;
    return 0;
}

/*
Sample input 1
Enter the size of array: 7
Enter the elements of array: 1 1 2 3 3 4 4
Output: 2 (all three methods)

Sample input 2
Enter the size of array: 5
Enter the elements of array: 4 1 2 1 2
Output: 4 (all three methods)

Dry run of XOR for 4 1 2 1 2:
4 ^ 1 = 5, 5 ^ 2 = 7, 7 ^ 1 = 6, 6 ^ 2 = 4  -> answer 4
*/