#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> fa(n + 1, 0), order;
    order.reserve(n);
    fa[1] = -1;
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u;
            order.push_back(v);
        }
    }
    vector<int> f00(n + 1), f01(n + 1), f10(n + 1), f11(n + 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int base = 0;
        int p1 = -1e18, p2 = -1e18;
        int q1 = -1e18, q2 = -1e18;
        int b1 = -1e18;
        int ip1 = -1, ip2 = -1;
        int iq1 = -1, iq2 = -1;
        int cnt = 0;
        for (int v : g[u]) {
            if (fa[v] != u) continue;
            base += f00[v];
            int gp = f10[v] - f00[v];
            int gq = f01[v] - f00[v];
            if (gp > p1) {
                p2 = p1; ip2 = ip1;
                p1 = gp; ip1 = cnt;
            } else if (gp > p2) {
                p2 = gp; ip2 = cnt;
            }
            if (gq > q1) {
                q2 = q1; iq2 = iq1;
                q1 = gq; iq1 = cnt;
            } else if (gq > q2) {
                q2 = gq; iq2 = cnt;
            }
            b1 = max(b1, f11[v] - f00[v]);
            ++cnt;
        }
            int v00 = base;
        int v10 = base + p1;
        int v01 = base + q1;
        int v11 = base + b1;
        int pp[2] = {p1, p2}, qq[2] = {q1, q2};
        int ipp[2] = {ip1, ip2}, iqq[2] = {iq1, iq2};
        for (int x = 0; x < 2; ++x) {
            for (int y = 0; y < 2; ++y) {
                if (ipp[x] != iqq[y]) {
                    v11 = max(v11, base + pp[x] + qq[y]);
                }
            }
        }            
        v10 = max(v10, a[u] + base + max(0LL, q1));
        v11 = max(v11, a[u] + base + q1 + q2);
        v01 = max(v01, -a[u] + base + max(0LL, p1));
        v11 = max(v11, -a[u] + base + p1 + p2);
        f00[u] = v00;
        f01[u] = v01;
        f10[u] = v10;
        f11[u] = v11;
    }
    cout << max({f00[1], f01[1], f10[1], f11[1]}) << '\n';
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T;
    for(cin >> T; T; T--) solve();
    return 0;
}
