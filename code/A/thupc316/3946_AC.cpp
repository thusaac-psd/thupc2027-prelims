#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

string a, b;
int n, m;
int num[30];

void solve() {
    cin >> a >> b;
    n = a.size(), m = b.size();
    if ((n & 1) != (m & 1)) {
        cout << 0;
        return ;
    }
    a = " " + a;
    b = " " + b;
    for (int i = 0; i < 26; ++i) num[i] = 0;
    for (int i = 1; i <= n; ++i) ++num[a[i] - 'a'];
    for (int i = 1; i <= m; ++i) --num[b[i] - 'a'];
    bool flag = true;
    for (int i = 0; i < 26; ++i) {
        num[i] = abs(num[i]);
        if (num[i] & 1) {
            flag = false; break;
        }
    }
    cout << (flag ? 1 : 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}