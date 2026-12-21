#include<bits/stdc++.h>
using namespace std;
string s;
int main(){
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)cout<<i<<' '<<i+(n-1)/2<<endl;
    cin>>s;
    int mn=m+1,mx=0;
    for(int i=0;i<m;i++)if(s[i]=='1'){
        mn=min(mn,i+1),mx=max(mx,i+1);
    }
    if(mx==0)cout<<n<<endl;
    else if(s[0]=='1')cout<<mx<<endl;
    else cout<<mn+(n-1)/2<<endl;
    return 0;
}