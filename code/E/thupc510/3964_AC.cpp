#include <bits/stdc++.h>
// #define int long long
// #define endl "\n"

using namespace std;

const int N=1e5+10;
int n, c[N];

void solve() {
    int n;
    cin>>n;
    vector<pair<int, int> > v;
    if (n%2==0) {
        for (int i=1; i<=n/2; i++) {
            v.emplace_back(i, i+n/2-1);
        }
    }
    else {
        for (int i=1; i<=n/2+1; i++) {
            v.emplace_back(i, i+n/2);
        }
    }
    cout<<v.size()<<endl;
    for (auto [l, r]:v) cout<<l<<" "<<r<<endl;
    string s;
    cin>>s;
    for (int i=0; i<s.size(); i++) {
        auto [l, r]=v[i];
        if (s[i]=='1') c[l]++, c[r+1]--;
        else c[1]++, c[n+1]--, c[l]--, c[r+1]++;
    }
    for (int i=1; i<=n; i++) c[i]+=c[i-1];
    for (int i=1; i<=n; i++) {
        if (c[i]==v.size()) {
            cout<<i<<endl;
        }
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T=1;
    // cin>>T;
    while (T--) solve();
    return 0;
}