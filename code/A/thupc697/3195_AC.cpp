#include <bits/stdc++.h>
#define int long long
using namespace std;
void solve() {
    string s, t;
    cin >> s >> t;
    vector<int> c(26), k(26);
    for (auto ch : s) {
        c[ch - 'a']++;
    }
    for (auto ch : t) {
        k[ch - 'a']++;
    }
    for (int i = 0; i < 26; i++) {
        if (abs(c[i] - k[i]) & 1) {
            cout << "0";
            return;
        }
    }
    cout << "1";
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}