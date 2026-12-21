#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
void solve() {
    int N;
    cin >> N;
    vector<ll> a(N + 2);
    for (int i = 1; i <= N; i++) cin >> a[i];
    ll s = 0;
    for (int i = 1; i <= N; i++) s += a[i];
    int n = 1, m = 1;
    while (s % 2 == 0) {
        s /= 2;
        n++;
    }
    while (s % 3 == 0) {
        s /= 3;
        m++;
    }
    vector f(n + 2, vector<int>(m + 2));
    vector r(n + 2, vector<int>(m + 2));
    vector u(n + 2, vector<int>(m + 2));
    vector st(n + 2, vector<vector<int>>(m + 2));
    int ok = 1;
    for (int i = 1; i <= N; i++) {
        if (a[i] % s != 0) {
            ok = 0;
            break;
        }
        a[i] /= s;
        int x = 1, y = 1;
        while (a[i] % 2 == 0) {
            a[i] /= 2;
            x++;
        }
        while (a[i] % 3 == 0) {
            a[i] /= 3;
            y++;
        }
        if (a[i] != 1) {
            ok = 0;
            break;
        }
        f[x][y]++;
        st[x][y].push_back(i);
    }
    vector<vector<int>> ans;
    if (ok) {
        for (int i = 1; i < n; i++) {
            int now = 0, need = 0;
            for (int j = m; j >= 1; j--) {
                now = f[i][j];
                need = r[i][j] * 3;
                if (now < need) {
                    need -= now;
                    now = 0;
                    r[i][j - 1] += need;   
                }
                else now -= need;
                if (now % 2 != 0) {
                    now++;
                    r[i][j - 1] = 1;
                }
                f[i][j] = 0;
                u[i][j] = now / 2;
                f[i + 1][j] += now / 2;
            }
            if (r[i][0]) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            for (int j = 1; j < m; j++) {
                int now = f[n][j];
                if (now % 3 != 0) {
                    ok = 0;
                    break;
                }
                r[n][j] = now / 3;
                f[n][j + 1] += now / 3;
                f[n][j] = 0;
            }
            if (ok) {
                for (int i = 1; i <= n; i++) {
                    for (int j = 1; j <= m; j++) {
                        while (r[i][j]) {
                            int x = st[i][j].back();
                            st[i][j].pop_back();
                            int y = st[i][j].back();
                            st[i][j].pop_back();
                            int z = st[i][j].back();
                            st[i][j].pop_back();
                            ans.push_back({3, x, y, z});
                            x = min(x, min(y, z));
                            st[i][j + 1].push_back(x);
                            r[i][j]--;
                        }
                        while (u[i][j]) {
                            int x = st[i][j].back();
                            st[i][j].pop_back();
                            int y = st[i][j].back();
                            st[i][j].pop_back();
                            ans.push_back({2, x, y});
                            x = min(x, y);
                            st[i + 1][j].push_back(x);
                            u[i][j]--;
                        }
                    }
                }
            }
        }
    }
    if (!ok) cout << "No\n";
    else {
        cout << "Yes\n";
        cout << ans.size() << "\n";
        for (auto &_ans : ans) {
            for (auto &x : _ans) cout << x << " ";
            cout << "\n";
        }
    }
}
int main() {
    cin.tie(0)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}