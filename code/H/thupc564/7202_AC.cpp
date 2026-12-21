#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
vector<pair<int, int>>mp[4000005];
int w[4000005];
int dep[4000005];
int dfs(int u, int f) {
    int res = u;
    for (auto [v, x] : mp[u])if (v != f) {
        dep[v] = dep[u] + x;
        int p = dfs(v, u);
        if (dep[p] > dep[res])res = p;
    }
    return res;
}
signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int mx = 0;
        for (int i = 1; i <= n; i++) {
            cin >> w[i];
            mx = max(mx, abs(w[i]));
        }
        for (int i = 1; i <= n * 2; i++) {
            mp[i].clear();
            if (i > n)w[i] = 0;
        }
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            int x = abs(w[u] - w[v]);
            mp[u].push_back({ v,x });
            mp[v].push_back({ u,x });
        }
        for (int i = 1; i <= n; i++) {
            int u = i, v = i + n;
            int x = abs(w[u] - w[v]);
            mp[u].push_back({ v,x });
            mp[v].push_back({ u,x });
        }
        dep[1] = 0;
        int p = dfs(1, 0);
        dep[p] = 0;
        int q = dfs(p, 0);
        cout << max(dep[q] / 2, mx) << endl;
    }
    return 0;
}