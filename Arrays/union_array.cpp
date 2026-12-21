#include<bits/stdc++.h>
using namespace std;
// vector<int> Unionarray(int a[],int b[],int n1,int n2){
//     vector<int>uarr;
//     //bruteforce tc=O(n1logn1+n2logn2+n1+n2) and sc=O(n1+n2)(because to return)
//     set<int>st;
//     for(int i=0;i<n1;i++){
//         st.insert(a[i]);
//     }
//     for(int i=0;i<n2;i++){
//         st.insert(b[i]);
//     }
//     for(auto it:st){
//         uarr.push_back(it);
//     }
//     return uarr; 
// }

// optimal solution sc=O(n1+n2) and tc=O(n)
vector<int> Unionarray(int a[],int b[],int n1,int n2){
    int i=0,j=0;
    vector<int>unionarr;
    while (i<n1 && j<n2)
    {
        if(a[i]<=b[j]){
            if(unionarr.size()==0 || unionarr.back()!=a[i])
                unionarr.push_back(a[i]);
            i++;
        }
        else{
            if(unionarr.size()==0 || unionarr.back()!=b[j])
                unionarr.push_back(b[j]);
            j++;
        }
    }
    while(i<n1){
        if(unionarr.size()==0 || unionarr.back()!=a[i])
            unionarr.push_back(a[i]);
        i++;
        
    }
    while(j<n2){
          if(unionarr.size()==0 || unionarr.back()!=b[j])
                unionarr.push_back(b[j]);
            j++;
    }
return unionarr;
}
int main(){
    vector<int>unionarr;
    int n1,n2;
    cout<<"enter the size of two arrays:";
    cin>>n1>>n2;
    
    int a[n1],b[n2];
    cout<<"enter the elements of the first array:";
    for(int i=0;i<n1;i++)cin>>a[i];
    cout<<"enter the elements of the second array:";
    for(int i=0;i<n2;i++)cin>>b[i];
    unionarr=Unionarray(a,b,n1,n2);
    cout<<"Union array is :\n";
    for(auto it:unionarr){
        cout<<it<<" ";
    }
    return 0;

}