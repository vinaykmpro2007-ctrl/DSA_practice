#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int maxi = 0;
        int cnt = 0;
        for(int i = 0; i < nums.size(); i++){
            if(nums[i] == 1){
                cnt++;
                maxi = max(cnt, maxi);
            }
            else cnt = 0;
        }
        return maxi;
    }
};

int main(){
    int n;
    cout << "Enter the size of array: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter the elements (0 or 1): ";
    for(int i = 0; i < n; i++) cin >> nums[i];

    Solution obj;
    int ans = obj.findMaxConsecutiveOnes(nums);
    cout << "Maximum consecutive ones: " << ans;
    return 0;
}