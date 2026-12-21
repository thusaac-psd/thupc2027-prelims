#include <bits/stdc++.h>
using namespace std;
//#define endl '\n'
#define pb push_back
#define ll long long
void solve() {
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for (int i=1;i<=m;i++) {
        cout<<i<<' '<<m+i-1<<endl;
    }
    string s;
    cin>>s;
    int idx=0;
    int ans=0;
    while (idx<m&&s[idx]=='0')ans+=2,idx++;
    while (idx<m&&s[idx]=='1')ans++,idx++;
    cout<<ans<<endl;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    //cin>>t;
    while (t--)solve();
}