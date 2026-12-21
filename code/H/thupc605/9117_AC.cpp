// Author: lzm0107

#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tid = 1; tid <= T; tid++) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) { cin >> a[i]; }
        vector<vector<int>> adj(n + 1);
        for (int u, v, i = 1; i < n; i++) {
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<array<long long, 2>> f(n + 1);
        vector<pair<long long, int>> first_add(n + 1), first_sub(n + 1), second_add(n + 1), second_sub(n + 1);
        vector<int> par(n + 1);
        auto calculate = [&](long long add, long long sub, int val) -> array<long long, 2> {
            add = max(add, sub - val);
            sub = max(sub, add + val);
            return {add, sub};
        };
        auto collect = [&](auto &&self, int u) -> void {
            for (auto v : adj[u]) {
                if (v == par[u]) { continue; }
                par[v] = u;
                self(self, v);
                if (f[v][0] > first_add[u].first) {
                    second_add[u] = first_add[u];
                    first_add[u] = {f[v][0], v};
                } else if (f[v][0] > second_add[u].first) {
                    second_add[u] = {f[v][0], v};
                }
                if (f[v][1] > first_sub[u].first) {
                    second_sub[u] = first_sub[u];
                    first_sub[u] = {f[v][1], v};
                } else if (f[v][1] > second_sub[u].first) {
                    second_sub[u] = {f[v][1], v};
                }
            }
            f[u] = calculate(first_add[u].first, first_sub[u].first, a[u]);
        };
        collect(collect, 1);
        vector<array<long long, 2>> rec(n + 1), g(n + 1);
        long long ans = numeric_limits<long long>::max();
        auto spread = [&](auto &&self, int u) -> void {
            g[u] = calculate(max(first_add[u].first, rec[u][0]), max(first_sub[u].first, rec[u][1]), a[u]);
            ans = min(ans, g[u][0] + g[u][1]);
            for (auto v : adj[u]) {
                if (v == par[u]) { continue; }
                long long v_add = max(rec[u][0], (v == first_add[u].second ? second_add[u].first : first_add[u].first));
                long long v_sub = max(rec[u][1], (v == first_sub[u].second ? second_sub[u].first : first_sub[u].first));
                rec[v] = calculate(v_add, v_sub, a[u]);
                self(self, v);
            }
        };
        spread(spread, 1);
        for (int u = 1; u <= n; u++) {
            for (auto v : adj[u]) {
                if (v < u || a[u] == a[v]) { continue; }
                if (par[u] == v) {
                    ans = min(ans, max(f[u][0], rec[u][0]) + max(f[u][1], rec[u][1]));
                } else {
                    ans = min(ans, max(f[v][0], rec[v][0]) + max(f[v][1], rec[v][1]));
                }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}