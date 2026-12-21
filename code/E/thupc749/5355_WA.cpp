#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n;cin>>n;cout<<n-1<<"\n";
    for(int i=1;i<n;i++){
        cout<<i<<" "<<i<<"\n";cout.flush();
    }
    string s;cin>>s;s=" "+s;
    for(int i=1;i<n;i++){
        if(s[i]=='1'){
            cout<<i;cout.flush();return 0;
        }
    }cout<<n;cout.flush();
    return 0;
}