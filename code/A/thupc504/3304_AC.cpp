#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s, t;
    cin >> s >> t;

    map<char, int> mp;
    for (char c : s) {
        mp[c] ^= 1;
    }
    for (char c : t) {
        mp[c] ^= 1;
    }

    bool flg = 1;
    for (auto &[_, x] : mp) {
        if (x) {
            flg = 0;
            break;
        }
    }

    cout << (int)flg;
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        solve();
    }
}