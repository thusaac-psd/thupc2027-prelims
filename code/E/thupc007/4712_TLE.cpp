#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using i64 = long long;
constexpr int inf = 1E9;

void solve() {
    int n;
    cin >> n;

    int m = (n + 1) / 2;
    cout << m << endl;

    int nt = n - 1;
    int lo = 1, hi = n;

    for (int i = 1; i <= (nt + 1) / 2; i++) {
        cout << i << " " << i + m - 1 << endl;
        int res;
        cin >> res;
        if (res) {
            lo = max(lo, i);
            hi = min(hi, i + m - 1);
        } else {
            if (lo < i) {
                hi = min(hi, i - 1);
            } else {
                lo = max(lo, i + m);
            }
        }
    }
    if (n & 1) {
        cout << n - 1 << " " << n - 1 << endl;
        int res;
        cin >> res;
        if (res) {
            lo = max(lo, n - 1);
            hi = min(hi, n - 1);
        } else {
            if (lo < n - 1) {
                hi = min(hi, n - 2);
            } else {
                lo = max(lo, n);
            }
        }
    }

    assert(lo == hi);
    cout << lo << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    solve();
    return 0;
}