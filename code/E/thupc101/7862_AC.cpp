#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;
const int mod = 998244353; // 1000000007
const int inf = 4000000000000000000LL;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    auto query = [&](int x) {
        cout << x << " " << x + (n + 1) / 2 - 1 << endl;
    };
    for (int i = 1; i <= m; i++) {
        query(i);
    }
    string ans;
    cin >> ans;
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        if (ans[i] == '1') {
            cnt++;
        }
    }
    int pos = (ans[0] == '1') ? cnt : 2 * m - cnt;
    cout << pos << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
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
