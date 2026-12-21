#include <bits/stdc++.h>
// #define int long long
#define endl "\n"

using namespace std;

void solve() {
    string s1, s2;
    cin>>s1>>s2;
    set<char> t1, t2;
    for (char c:s1) {
        if (t1.count(c)) t1.erase(c);
        else t1.insert(c);
    }
    
    for (char c:s2) {
        if (t2.count(c)) t2.erase(c);
        else t2.insert(c);
    }
    if (t1==t2) cout<<"1";
    else cout<<"0";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T=1;
    cin>>T;
    while (T--) solve();
    return 0;
}