// Author: lzm0107

#include <bits/stdc++.h>

using namespace std;

constexpr int kMod = 1'000'000'007;

inline void Inc(int &x, int y) {
    if (int(unsigned(x += y) - kMod) >= 0) { x -= kMod; }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tid = 1; tid <= T; tid++) {
        int n, k;
        cin >> n >> k;
        vector<vector<int>> adj(n + 1);
        for (int u, v, i = 1; i < n; i++) {
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        if (k == 0) {
            int ans = 0;
            for (int st = 1; st <= n; st++) {
                auto dfs = [&](auto &&self, int u, int dis, int par, int cur) -> void {
                    if (a[u] == a[st] + dis && u != st) {
                        Inc(ans, cur);
                        Inc(cur, cur);
                    }
                    for (auto v : adj[u]) {
                        if (v == par) { continue; }
                        self(self, v, dis + 1, u, cur);
                    }
                };
                dfs(dfs, st, 0, 0, 1);
                Inc(ans, 1);
            }
            cout << ans << '\n';
        } else if (k > 0 || k % 2 != 0) {
            int ans = 0;
            for (int st = 1; st <= n; st++) {
                Inc(ans, 1);
                auto dfs = [&](auto &&self, int u, int dis, int par) -> void {
                    if (u > st && abs(a[u] - a[st]) == dis + k) {
                        Inc(ans, 1);
                    }
                    for (auto v : adj[u]) {
                        if (v == par) { continue; }
                        self(self, v, dis + 1, u);
                    }
                };
                dfs(dfs, st, 0, 0);
            }
            cout << ans << '\n';
        } else {
            int ans = n;
            for (int st = 1; st <= n; st++) {
                auto dfs = [&](auto &&self, int u, int dis, int par) -> void {
                    if (u > st && abs(a[u] - a[st]) == dis + k) {
                        Inc(ans, 1);
                    }
                    for (auto v : adj[u]) {
                        if (v == par) { continue; }
                        self(self, v, dis + 1, u);
                    }
                };
                dfs(dfs, st, 0, 0);
            }
            for (int root = 1; root <= n; root++) {
                vector<int> dfn(n + 1), dfo, bot(n + 1);
                vector<int> par(n + 1);
                vector<int> dis(n + 1);
                auto dfs = [&](auto &&self, int u) -> void {
                    dfo.push_back(u);
                    dfn[u] = (int)dfo.size() - 1;
                    for (auto v : adj[u]) {
                        if (v == par[u]) { continue; }
                        par[v] = u;
                        dis[v] = dis[u] + 1;
                        self(self, v);
                    }
                    bot[u] = (int)dfo.size() - 1;
                };
                dfs(dfs, root);
                vector<int> vals;
                vector<int> nv(n + 1);
                for (int i = 1; i <= n; i++) {
                    if (i == root) { continue; }
                    if (dis[i] <= -k / 2) {
                        nv[i] = a[i] + dis[i] + k;
                        vals.push_back(a[i] + dis[i] + k);
                    } else {
                        nv[i] = a[i] - dis[i];
                        vals.push_back(a[i] - dis[i]);
                    }
                }
                sort(vals.begin(), vals.end());
                vals.erase(unique(vals.begin(), vals.end()), vals.end());
                for (int i = 1; i <= n; i++) {
                    if (i == root) { continue; }
                    nv[i] = lower_bound(vals.begin(), vals.end(), nv[i]) - vals.begin();
                }

                constexpr int kMaxN = 2'000;
                static int dp[kMaxN + 10][2][2][4];
                memset(dp, 0x00, vals.size() * sizeof(*dp));
                for (int i = 0; i < (int)vals.size(); i++) {
                    dp[i][0][0][0] = 1;
                }
                for (auto u : adj[root]) {
                    static int nex[kMaxN + 10][2][2][4];
                    memcpy(nex, dp, vals.size() * sizeof(*dp));
                    for (int vid = dfn[u]; vid <= bot[u]; vid++) {
                        int v = dfo[vid];
                        if (dis[v] < -k / 2) {
                            for (int emax = 0; emax < 2; emax++) {
                                for (int cnt = 0; cnt < 4; cnt++) {
                                    Inc(nex[nv[v]][emax][1][min(3, cnt + 1)], dp[nv[v]][emax][0][cnt]);
                                }
                            }
                        } else if (dis[v] == -k / 2) {
                            for (int emax = 0; emax < 2; emax++) {
                                for (int emin = 0; emin < 2; emin++) {
                                    for (int cnt = 0; cnt < 4; cnt++) {
                                        Inc(nex[nv[v]][emax][emin][min(3, cnt + 1)], dp[nv[v]][emax][emin][cnt]);
                                    }
                                }
                            }
                        } else {
                            for (int emin = 0; emin < 2; emin++) {
                                for (int cnt = 0; cnt < 4; cnt++) {
                                    Inc(nex[nv[v]][1][emin][min(3, cnt + 1)], dp[nv[v]][0][emin][cnt]);
                                }
                            }
                        }
                    }
                    memcpy(dp, nex, vals.size() * sizeof(*dp));
                }
                for (int i = 0; i < (int)vals.size(); i++) {
                    for (int emax = 0; emax < 2; emax++) {
                        for (int emin = 0; emin < 2; emin++) {
                            Inc(ans, dp[i][emax][emin][3]);
                        }
                    }
                }
            }
            cout << ans << '\n';
        }
    }
    return 0;
}