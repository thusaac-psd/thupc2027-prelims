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

    vector<pair<int, int>> a;
    for (int i = 1; i <= (nt + 1) / 2; i++) {
        a.emplace_back(i, i + m - 1);
    }
    if (n & 1) {
        a.emplace_back((n + 1) / 2, n - 1);
    }
    for (auto [l, r] : a) {
        cout << l << " " << r << endl;   
    }

    string s;
    cin >> s;
    for (int i = 0; i < m; i++) {
        auto [l, r] = a[i];
        if (s[i] == '1') {
            lo = max(lo, l);
            hi = min(hi, r);
        }
    }
    for (int i = 0; i < m; i++) {
        auto [l, r] = a[i];
        if (s[i] == '0') {
            if (lo < l) {
                hi = min(hi, l - 1);
            }
            if (hi > r) {
                lo = max(lo, r + 1);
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