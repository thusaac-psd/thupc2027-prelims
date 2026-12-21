#include<bits/stdc++.h>
using namespace std;
string s;
int main(){
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl;
    for (int i=1;i<=(n+1)/2;i++){
        cout<<i<<' '<<i+(n-1)/2<<endl;
    }
    cin>>s;
    if (s[0]=='1'){
        int ans=0;
        for (char x:s) ans+=x-'0';
        cout<<ans<<endl;
    }
    else{
        int ans=n+n%2;
        for (char x:s) ans-=x-'0';
        cout<<ans<<endl;
    }
}
