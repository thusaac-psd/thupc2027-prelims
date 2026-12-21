#include<bits/stdc++.h>
using namespace std;
main(){
    int n;
    cin>>n;
    cout<<n-1<<endl;
    for(int i=1;i<n;i++)cout<<"1 "<<i<<endl;
    string s;
    cin>>s;
    for(char ch:s)n-=ch=='1';
    cout<<n<<endl;
}