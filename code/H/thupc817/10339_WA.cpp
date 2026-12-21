#include <bits/stdc++.h>
#include <cassert>

const int N = 2e6 + 7;

int n;
long long a[N];
std::vector<int> G[N];

long long f[N], g[N];

void dfs(int u, int fa) {
    long long mxp = 0, mxs = 0;
    long long mx2p = 0, mx2s = 0;
    f[u] = g[u] = 0;
    for (int v : G[u]) {
        if (v == fa)
            continue;
        dfs(v, u);
        f[u] += f[v];

        long long p = (g[v] + a[v]) / 2, s = (g[v] - a[v]) / 2;
        assert(p + s == g[v] && p - s == a[v]);

        if (p >= mxp)
            mx2p = mxp, mxp = p;
        else if (p > mx2p)
            mx2p = p;
        if (s >= mxs)
            mx2s = mxs, mxs = s;
        else if (s > mx2s)
            mx2s = s;
    }
    g[u] = mx2p + mx2s;
    mxp -= mx2p, mxs -= mx2s;

    long long nw = mx2p - mx2s;
    if (nw < a[u]) {
        g[u] += a[u] - nw;
        mxp -= std::min(a[u] - nw, mxp);
    } else {
        g[u] += nw - a[u];
        mxs -= std::min(nw - a[u], mxs);
    }
    g[u] += std::min(mxp, mxs) * 2;
    f[u] += mxp + mxs - std::min(mxp, mxs) * 2;
    // std::cout << u << ' ' << f[u] << ' ' << g[u] << '\n';
}

void solve() {
    std::cin >> n;
    for (int i = 1; i <= n; ++i)
        std::cin >> a[i], G[i].clear();
    for (int i = 1, u, v; i < n; ++i)
        std::cin >> u >> v, G[u].push_back(v), G[v].push_back(u);
    dfs(1, 0);
    std::cout << (f[1] + g[1]) << '\n';
}

int main() {
    std::cin.tie(0), std::cout.tie(0), std::ios::sync_with_stdio(false);
    int t;
    std::cin >> t;
    while (t--)
        solve();
    return 0;
}