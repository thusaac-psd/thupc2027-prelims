/*丛雨天下第一Ciallo～(∠・ω< )⌒☆*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
using ld = long double;
using pii = pair<int, int>;
using tiii = tuple<int, int, int>;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const int mod = 998244353;
const int MOD = 1e9 + 7;
const ld EPS = 1e-12;
const ld PI = acos(-1);
void solve() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    vector c(26, vector<int>(2));
    vector d(26, vector<int>(2));
    for (int i = 0; i < n; i++) {
        c[a[i] - 'a'][i & 1]++;
    }
    for (int i = 0; i < m; i++) {
        d[b[i] - 'a'][i & 1]++;
    }
    for (int i = 0; i < 26; i++) {
        if ((c[i][0] + c[i][1]) % 2 != (d[i][0] + d[i][1]) % 2) {
            cout << 0;
            return;
        }
    }
    int c0 = 0, c1 = 0;
    for (int i = 0; i < 26; i++) {
        c0 += abs(c[i][0] - d[i][0]);
        c1 += abs(c[i][1] - d[i][1]);
    }
    if (c0 % 2 == c1 % 2) {
        cout << 1;
    } else {
        cout << 0;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }
    return 0;
}