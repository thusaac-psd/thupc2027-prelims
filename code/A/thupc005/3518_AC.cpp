#include<bits/stdc++.h>
using  namespace std;

string s,t;
int c[30];

void solve() {
    for(int i = 0;i<30;i++) c[i] = 0;
    cin>>s>>t;
    if((s.size() ^ t.size()) & 1) {
        cout<<0;
        return;
    }
    for(int i = 0;i<s.size();i++) c[s[i] - 'a']++;
    for(int i = 0;i<t.size();i++) c[t[i] - 'a']--;
    bool flag = true;
    for(int i = 0;i<30;i++) if(c[i] % 2) flag = false;
    if(flag) {
        cout<<1;
        return;
    }else cout<<0;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}