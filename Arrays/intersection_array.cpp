
#include <bits/stdc++.h>
using namespace std;
// bruteforce sc=O(n2) tc=O(n1xn2)
// vector<int> intersec(int a[], int n1, int n2, int b[])
// {

//     vector<int> ans;
//     vector<int> visit(n2, 0);

//     for (int i = 0; i < n1; i++)
//     {

//         for (int j = 0; j < n2; j++)
//         {

//             if (a[i] == b[j] && visit[j] == 0)
//             {

//                 ans.push_back(a[i]);
//                 visit[j] = 1;
//                 break;
//             }
//             if (b[j] > a[i])
//                 break;
//         }
//     }

//     return ans;
// }

// optimal. solution tc=O(n1+n2) sc=O(1)
vector<int> intersec(int a[],int n1,int n2,int b[]){
    int i=0,j=0;
    vector<int> ans;
    while(i<n1 && j<n2){
        if(a[i]<b[i]){
            i++;
        }
        else if(a[i]>b[i]){
            j++;
        }
        else{
            ans.push_back(a[i]);
            i++;j++;
        }
    }
    return ans;

}
int main()
{

    int n1, n2;

    cout << "Enter the size of two arrays: ";
    cin >> n1 >> n2;

    vector<int> a(n1), b(n2);

    cout << "Enter the elements of the first array: ";
    for (int i = 0; i < n1; i++)
        cin >> a[i];

    cout << "Enter the elements of the second array: ";
    for (int i = 0; i < n2; i++)
        cin >> b[i];

    vector<int> anss = intersec(a.data(), n1, n2, b.data());

    cout << "Intersection is: ";

    for (int i = 0; i < anss.size(); i++)
        cout << anss[i] << " ";

    return 0;
}
