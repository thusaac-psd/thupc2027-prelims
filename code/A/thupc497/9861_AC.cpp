#include <bits/stdc++.h>
using namespace std;

int work(string s) {
    int res = 0;
    for (auto &x : s) {
        res ^= 1 << (x - 'a');
    }
    return res;
}

void solve() {
    string a, b;
    cin >> a >> b;
    if (work(a) == work(b)) cout << 1;
    else cout << 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}