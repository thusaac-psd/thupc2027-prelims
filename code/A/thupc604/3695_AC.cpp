#include<bits/stdc++.h>
using namespace std;

void solve() {
    map<char, int> mp;
    int n;
    string s, t;
    cin >> s >> t;
    for(char c : s) mp[c] ^= 1;
    for(char c : t) mp[c] ^= 1;
    for(auto p : mp) if(p.second) return cout << "0", void();
    cout << "1";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0);
    // freopen(".in", "r", stdin);
    int T; cin >> T; while(T--) solve();
    return 0;
}