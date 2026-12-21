#include <bits/stdc++.h>

using namespace std;

#define V vector

void solve() {
    V < int > cnt(30);
    string a, b; cin >> a >> b;
    for (auto x : a) cnt[x - 'a'] ++;
    for (auto x : b) cnt[x - 'a'] ++;
    for (int i = 0; i < 26; ++ i)
        if (cnt[i] & 1) { cout << '0'; return; }
    cout << '1';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t --) solve();
}