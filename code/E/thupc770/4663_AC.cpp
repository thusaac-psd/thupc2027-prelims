#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    int m = (n + 1) / 2;
    cout << m << "\n";
    for(int i = 1; i <= m; i++) {
        int l = i;
        int r = min(i + m - 1, n);
        cout << l << " " << r << "\n";
    }
    cout.flush();
    string a; cin >> a;
    int cnt = 0;
    for(auto u : a) if(u == '1') ++cnt;
    bool p = true, s = false;
    for(char c : a) {
        if(c == '0') s = true;
        else if(s) { p = false; break; }
    }
    int ans = 0;
    if(p) ans = (cnt == 0) ? 2 * m : cnt;
    else ans = 2 * m - cnt;
    if(ans < 1) ans = 1;
    if(ans > n) ans = n;
    cout << ans << "\n";
    cout.flush();
    return 0;
}