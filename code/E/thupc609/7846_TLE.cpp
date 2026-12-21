#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using f128 = long double;

void solve() {
    int n;
    cin >> n;

    int m = n / 2 + n % 2;
    cout << m << '\n';

    for (int i = 1; i <= m; i++) {
        cout << i << ' ' << i + m - 1 << '\n';
    }
    cout << flush;

    string s;
    cin >> s;

    int ans = s[0] == '1' ? 0 : m;
    for (auto i : s) if (s[i] == s[0]) { ans++; }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t--) { solve(); }
}
