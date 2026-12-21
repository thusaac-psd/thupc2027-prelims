// Author: lzm0107

#include <bits/stdc++.h>

using namespace std;

struct State {
    long long cnt[4];
    State& operator+=(State rhs) {
        long long res[4] = {};
        
        long long t0 = min(cnt[0], rhs.cnt[0]);
        cnt[0] -= t0, rhs.cnt[0] -= t0; res[0] += t0;
        long long t1 = min(cnt[2], rhs.cnt[0]);
        cnt[2] -= t1, rhs.cnt[0] -= t1; res[0] += t1, res[1] += t1;
        long long t2 = min(cnt[2], rhs.cnt[2]);
        cnt[2] -= t2, rhs.cnt[2] -= t2; res[0] += t2, res[1] += t2;
        long long t3 = min(cnt[0], rhs.cnt[2]);
        cnt[0] -= t3, rhs.cnt[2] -= t3; res[0] += t3, res[3] += t3;
        res[2] += rhs.cnt[0] + rhs.cnt[2];

        long long t4 = min(cnt[1], rhs.cnt[1]);
        cnt[1] -= t4, rhs.cnt[1] -= t4; res[1] += t4;
        long long t5 = min(cnt[3], rhs.cnt[1]);
        cnt[3] -= t5, rhs.cnt[1] -= t5; res[1] += t5, res[0] += t5;
        long long t6 = min(cnt[3], rhs.cnt[3]);
        cnt[3] -= t6, rhs.cnt[3] -= t6; res[1] += t6, res[0] += t6;
        long long t7 = min(cnt[1], rhs.cnt[3]);
        cnt[1] -= t7, rhs.cnt[3] -= t7; res[1] += t7, res[2] += t7;
        res[3] += rhs.cnt[1] + rhs.cnt[3];

        cnt[0] += res[0], cnt[1] += res[1], cnt[2] += res[2], cnt[3] += res[3];
        
        return *this;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tid = 1; tid <= T; tid++) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        vector<vector<int>> adj(n + 1);
        for (int u, v, i = 1; i < n; i++) {
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<State> dp(n + 1);
        auto dfs = [&](auto &&self, int u, int par) -> void {
            dp[u].cnt[0] = dp[u].cnt[1] = dp[u].cnt[2] = dp[u].cnt[3] = 0;
            if (a[u] < 0) {
                dp[u].cnt[0] = -a[u];
            } else if (a[u] > 0) {
                dp[u].cnt[1] = a[u];
            }
            for (auto v : adj[u]) {
                if (v == par) { continue; }
                self(self, v, u);
                dp[u] += dp[v];
            }
        };
        dfs(dfs, 1, 0);
        cout << dp[1].cnt[0] + dp[1].cnt[1] + dp[1].cnt[2] + dp[1].cnt[3] << '\n';
    }
    return 0;
}