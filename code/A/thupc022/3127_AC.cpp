#include<bits/stdc++.h>
using namespace std;
string a,b;
int ct[100100];
void solve(){
    cin>>a>>b;
    for (int i=0;i<26;i++)ct[i]=0;
    for (auto i:a)
    ct[i-'a']^=1;
    for (auto i:b)
    ct[i-'a']^=1;
    for (int i=0;i<26;i++)
    if(ct[i])return cout<<0,void();
    cout<<1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
    cout<<"\n";
}