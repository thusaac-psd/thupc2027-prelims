#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define pb push_back
#define ll long long
void solve() {
    string s1,s2;
    cin>>s1>>s2;
    int n=s1.length(),m=s2.length();
    if (n%2!=m%2) {
        cout<<"0";
        return;
    }
    int cnt[26]={};
    for (int i=0;i<n;i++) {
        cnt[s1[i]-'a']^=1;
    }
    for (int i=0;i<m;i++) {
        cnt[s2[i]-'a']^=1;
    }
    for (int i=0;i<26;i++) {
        if (cnt[i]) {
            cout<<0;
            return;
        }
    }
    cout<<1;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    cin>>t;
    while (t--)solve();
}