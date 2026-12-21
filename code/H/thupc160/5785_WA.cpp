#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 5;
int n, a[N], x[N], ans, lsh[N];
vector<int> g[N];
void dfs(int u, int fa) {
    ans += abs(a[u]);
    for (auto v : g[u]) {
        if (v == fa) continue;
        dfs(v, u);
    }
    lsh[0] = 0;
    int nw = 2;
    for (auto v : g[u]) {
        // if (v == fa) continue;
        /*
            x[u] + t < x[v], x[u] + a[u] + t < x[v] + a[v]
        */
        if (x[u] < x[v]) nw--, lsh[++lsh[0]] = x[v] - x[u];
        if (x[u] + a[u] < x[v] + a[v]) nw--, lsh[++lsh[0]] = x[v] + a[v] - (x[u] + a[u]);
    }
    sort(lsh + 1, lsh + 1 + lsh[0]);
    lsh[0] = unique(lsh + 1, lsh + 1 + lsh[0]) - lsh - 1;
    // cerr << nw << "\n";
    int st = 1, lst = 0;
    int tmp = x[u];
    for (int i = 2; i <= lsh[0] + 1; i++) {
        if (i == lsh[0] + 1 || lsh[i] != lsh[i - 1]) {
            if (nw < 0) (ans += (lsh[i - 1] - lst) * nw), x[u] += lsh[i - 1] - lst;
            nw += i - st;
            lst = lsh[i - 1];
            st = i;
        }
    }
    // cerr << nw << "\n";
    // cerr << u << " " << x[u] - tmp << "\n";
}
void solve() {
    for (int i = 0; i <= n + 1; i++) {
        x[i] = 0, g[i].clear();
    }
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        x[i] = (a[i] >= 0 ? 0 : -a[i]);
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans = 0;
    dfs(1, 0);
    cout << ans << "\n";
}
signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}