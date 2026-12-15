
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// 1. BRUTE FORCE
// Time: O(N^2), Space: O(1)

vector<int> twoSumBrute(vector<int>& arr, int target)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] + arr[j] == target)
                return {i, j};
        }
    }

    return {-1, -1};
}


// 2. BETTER - HASHING
// Time: O(N) average, Space: O(N)

vector<int> twoSumBetter(vector<int>& arr, int target)
{
    unordered_map<int, int> mpp;

    for (int i = 0; i < arr.size(); i++)
    {
        int required = target - arr[i];

        if (mpp.find(required) != mpp.end())
            return {mpp[required], i};

        mpp[arr[i]] = i;
    }

    return {-1, -1};
}


// 3. OPTIMAL - TWO POINTERS
// Time: O(N log N), Space: O(N)

vector<int> twoSumOptimal(vector<int>& arr, int target)
{
    vector<pair<int, int>> temp;

    for (int i = 0; i < arr.size(); i++)
        temp.push_back({arr[i], i});

    sort(temp.begin(), temp.end());

    int left = 0;
    int right = temp.size() - 1;

    while (left < right)
    {
        int sum = temp[left].first + temp[right].first;

        if (sum == target)
            return {temp[left].second, temp[right].second};

        else if (sum < target)
            left++;

        else
            right--;
    }

    return {-1, -1};
}


// DISPLAY RESULT
void display(vector<int> ans)
{
    if (ans[0] == -1)
        cout << "No pair found\n";
    else
        cout << "Indices: " << ans[0] << " " << ans[1] << endl;
}


// MAIN FUNCTION
int main()
{
    int n, target;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "Enter target: ";
    cin >> target;

    cout << "\n1. Brute Force:\n";
    display(twoSumBrute(arr, target));

    cout << "\n2. Better (Hashing):\n";
    display(twoSumBetter(arr, target));

    cout << "\n3. Optimal (Two Pointers):\n";
    display(twoSumOptimal(arr, target));

    return 0;
}
