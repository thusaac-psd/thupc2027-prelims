#include<bits/stdc++.h>
using namespace std;
string ans;
inline void solve() {
    string a,b;
    cin>>a>>b;
    int x[27]={},y[27]={};
    for (auto u:a) x[u-'a']++;
    for (auto u:b) y[u-'a']++;
    for (int i=0;i<26;i++) {
        if (abs(x[i]-y[i])&1) {
            ans+='0';
            return;
        }
    }
    ans+='1';
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while (T--) solve();
    cout<<ans;
}