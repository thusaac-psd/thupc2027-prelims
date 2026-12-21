#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+10;
const int p=998244353;
int n,m,a[N],ans;
string s,t;
void solve(){
    cin>>s>>t;
    map<int,int> mp;
    for(char ch:s) mp[ch]++;
    for(char ch:t) mp[ch]--;
    for(auto [x,y]:mp) if(y&1) return cout<<"0",void();
    cout<<"1";
}
signed main(){
    int _;
    cin>>_;
    while(_--) solve();
    return 0;
}