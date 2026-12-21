#include<bits/stdc++.h>
using namespace std;
void solve() {
    int n, m;
    cin >> n;
    m = (n + 1) / 2;
    cout << m<<"\n";
    int l = 1, r = m;
    for (int i = 0; i < m; i++) {
        cout << l << " " << r<<"\n";
        l++;
        r = min(r + 1, n);
    }
    cout.flush();
    string s;
    cin >> s;
    int res = 0;
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        if (s[i] == '1') cnt++;
    }
    if (s[0] == '1') res = cnt;
    else res = 2 * m - cnt;
    cout << res << "\n";
    cout.flush();
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
