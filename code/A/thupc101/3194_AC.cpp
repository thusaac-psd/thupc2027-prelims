#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;
const int mod = 998244353; // 1000000007
const int inf = 4000000000000000000LL;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    const int n = 26;
    string a, b;
    cin >> a >> b;
    vector<int> cnt_a(n + 1), cnt_b(n + 1);
    for (int i = 0; i < (int)a.size(); i++) {
        cnt_a[a[i] - 'a']++;
    }
    for (int i = 0; i < (int)b.size(); i++) {
        cnt_b[b[i] - 'a']++;
    }
    for (int i = 0; i < n; i++) {
        if (cnt_a[i] % 2 != cnt_b[i] % 2) {
            cout << 0;
            return;
        }
    }
    cout << 1;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}

/*
//  __   __              _     _ __  __
//  \ \ / /_   _  _   _ | | __(_)\ \/ /
//   \ V /| | | || | | || |/ /| | \  /
//    | | | |_| || |_| ||   < | | /  \
//    |_|  \__,_| \__,_||_|\_\|_|/_/\_\
*/
