#include<bits/stdc++.h>
using namespace std;

int miss(int a[], int n){
   // Bruteforce method tc=O(n*n) sc=O(1)
    // for(int i = 1; i <= n + 1; i++){
    //     int flag = 0;
    //     for(int j = 0; j < n; j++){
    //         if(a[j] == i){
    //             flag = 1;
    //             break;
    //         }
    //     }
    //     if(flag == 0)      
    //         return i;
    // }
    // return -1; 

    // better solution  tc=O(n+n=2n=n) sc=O(n)
    // int hashs[n+2]={0};
    // for(int i = 0; i < n; i++){          
    //         hashs[a[i]] = 1;
    // }
    // for(int i = 1; i <= n + 1; i++){     
    //     if(hashs[i] == 0)
    //         return i;
    // }
    // return -1;
    
    // optimal solution tc=O(n) sc=O(1)

    // sum menthod 
    // int sum1=n*(n+1)/2;
    // int sum2=0;
    // for(int i=0;i<n-1;i++){
    //     sum2 +=a[i];
    // }
    // return sum1-sum2;

   // XOR method  
   int xor1=0,xor2=0;
   for(int i=0;i<n-1;i++){
        xor2=xor2^a[i];
        xor1=xor1^(i+1);
   }
   xor1=xor1^n;
   return xor1^xor2;
   // Xor method is better then sum approach because for higher value of n like 10^5 cannot be solved by sum approach
   // as sum approach depends on vlaue of n

}

int main(){
    int n;
    cout << "Enter the size of array: ";
    cin >> n;
    int a[n];
    cout << "Enter the elements of array: ";
    for(int i = 0; i < n; i++) cin >> a[i];

    int mn = miss(a, n);
    if(mn > 0)
        cout << "Missing number in the array: " << mn;
    else
        cout << "No number is missing";
    return 0;
}
