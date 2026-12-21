#include<bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1), p(n + 1), m(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        vector<vector<int>> edg(n + 1);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            edg[u].push_back(v);
            edg[v].push_back(u);
        }
        auto dfs = [&](int x, int fa, auto self) -> void {
            int record_p = 0, record_m = 0;
            for (auto y: edg[x]) {
                if (y == fa) continue;
                self(y, x, self);
                if (p[y] > 0) {
                    if (p[y] >= p[record_p]) {
                        p[x] = p[record_p];
                        p[record_p] = 0;
                        record_p = y;
                    }
                    else {
                        p[x] = max(p[x], p[y]);
                        p[y] = 0;
                    }
                }
                if (m[y] > 0) {
                    if (m[y] >= m[record_m]) {
                        m[x] = m[record_m];
                        m[record_m] = 0;
                        record_m = y;
                    }
                    else {
                        m[x] = max(m[x], m[y]);
                        m[y] = 0;
                    }
                }
            }
            if (record_p) {
                p[record_p] -= p[x];
                a[x] += p[x];
            }
            if (record_m) {
                m[record_m] -= m[x];
                a[x] -= m[x];
            }
            if (a[x] > 0) {
                if (m[record_m] > 0) {
                    long long temp = min(a[x], m[record_m]);
                    m[record_m] -= temp;
                }
                m[x] += a[x];
            }
            if (a[x] < 0) {
                if (p[record_p] > 0) {
                    long long temp = min(-a[x], p[record_p]);
                    p[record_p] -= temp;
                }
                p[x] -= a[x];
            }
        };
        dfs(1, 0, dfs);
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += p[i] + m[i];
            // cerr << "DEBUG" << i << " p[i]" << p[i] << " m[i]" << m[i] << endl;
        }
        cout << ans << endl;
    }
}