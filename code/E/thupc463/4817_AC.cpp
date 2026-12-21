#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using ld = long double;
using i128 = __int128;
const i64 inf = 1e18;
const i64 P = 998244353;
void solve() {
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for(int i = 1; i <= m; i++) {
        cout << i << ' ' << (n - m - 1) + i << endl;
    }
    vector<int> a(n + 2, 0);
    for(int i = 1; i <= m; i++) {
        int l = i, r = (n - m - 1) + i;
        char x;
        cin >> x;
        if(x == '0') {
            a[l] += 1;
            a[r + 1] += -1;
        }
        else {
            a[1] += 1;
            a[l] -= 1;
            a[r + 1] += 1;
        }
    }
    for(int i = 1; i <= n; i++)
        a[i] += a[i - 1];
    for(int i = 1; i <= n; i++) {
        if(a[i] == 0) {
            cout << i;
            return;
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout << fixed << setprecision(10);
    int t = 1;
    // cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}