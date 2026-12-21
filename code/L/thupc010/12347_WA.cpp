#include<iostream>
#include<vector>
#include<algorithm>
constexpr const int p = 1e9 + 7;
constexpr int plus(int x, int y) { return x + y >= p ? x + y - p : x + y; }
constexpr int mul(int x, int y) { return 1ll * x * y % p; }
std::vector<int> e[2003];
int dist[2003][2003], dep[2003], par[2003], a[2003], n, k, T, b[2003];
int dis(int u, int v) {
    if (u == v) return 0;
    if (dist[u][v]) return dist[u][v];
    int ret = 0;
    if (dep[u] <= dep[v]) ret = dis(u, par[v]) + 1;
    else ret = dis(par[u], v) + 1;
    return dist[u][v] = dist[v][u] = ret;
}
void dfs(int u, int p) {
    par[u] = p;
    for (int v : e[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1, dfs(v, u);
    }
}
int ans, p2[100005];
int abs(int x, int y) { return x > y ? x - y : y - x; }
void solve0(int u, int r, int par, int c) {
    if (a[u] >= a[r] && a[u] - a[r] == dis(u, r)) c++;
    if (c > 2) {
        ans = plus(ans, plus(p - 1, p2[c - 2]));
    }
    for (int v : e[u]) {
        if (v == par) continue;
        solve0(v, r, u, c);
    }
}
int f[2003][2003], g[3][2003];
void solven(int u, int r, int par, int d) {
    if (d == 0) return f[r][a[u]]++, void();
    for (int v : e[u]) {
        if (v == par) continue;
        solven(v, r, u, d - 1);
    }
}
int main() {
    std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
    std::cin >> T;
    p2[0] = 1;
    for (int i = 1; i <= 2000; i++) p2[i] = mul(p2[i - 1], 2);
    while (T--) {
        std::cin >> n >> k;
        for (int i = 1; i <= n; i++) {
            e[i].clear();
            for (int j = 1; j <= n; j++) dist[i][j] = 0;
        }
        for (int i = 1; i < n; i++) {
            int u, v; std::cin >> u >> v;
            e[u].push_back(v), e[v].push_back(u);
        }
        for (int i = 1; i <= n; i++) std::cin >> a[i];
        ans = n;
        dfs(1, 1);
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (abs(a[i], a[j]) == dis(i, j) + k) ans++;
            }
        }
        if (k == 0) {
            for (int i = 1; i <= n; i++) solve0(i, i, i, 0);
        }
        if (k < 0 && k % 2 == 0) {
            int d = -k / 2;
            for (int i = 1; i <= n; i++) b[i] = a[i];
            std::sort(b + 1, b + n + 1);
            for (int i = 1; i <= n; i++) a[i] = std::lower_bound(b + 1, b + n + 1, a[i]) - b;
            for (int r = 1; r <= n; r++) {
                for (int i = 1; i <= n; i++) g[0][i] = 1;
                for (int i = 1; i <= n; i++) g[1][i] = 0;
                for (int i = 1; i <= n; i++) g[2][i] = 0;
                for (int u : e[r]) {
                    for (int i = 1; i <= n; i++) f[u][i] = 0;
                    solven(u, u, u, d - 1);
                    for (int i = 1; i <= n; i++) {
                        ans = plus(ans, mul(g[2][i], f[u][i]));
                        g[2][i] = plus(g[2][i], mul(g[2][i], f[u][i]));
                        for (int t = 2; t > 0; t--) {
                            g[t][i] = plus(g[t][i], mul(g[t - 1][i], f[u][i]));
                        }
                    }
                }
            }
        }
        std::cout << ans << '\n';
    }
}

