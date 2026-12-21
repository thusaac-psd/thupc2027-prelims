#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n;
    cin >> n;
    string ans;
    for (int i = 1; i <= n; i++) {
        string s, t;
        cin >> s >> t;
        vector<int> c(26);
        for (auto &x : s) c[x - 'a']++;
        for (auto &x : t) c[x - 'a']--;
        int ok = 1;
        for (int i = 0; i < 26; i++) {
            if (abs(c[i]) % 2 != 0) {
                ok = 0;
                break;
            }
        }
        ans += char('0' + ok);
    }
    cout << ans << "\n";
}
int main() {
    cin.tie(0)->sync_with_stdio(false);
    solve();
    return 0;
}