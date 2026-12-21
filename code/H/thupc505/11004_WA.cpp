#include <bits/stdc++.h>

using i64 = long long;

void Main() {
    int n;
    std::cin >> n;

    std::vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> a[i];
    auto copy = a;

    std::vector<std::vector<int>> G(n + 1);
    for (int rep = 0, u, v; rep < n - 1; ++rep) std::cin >> u >> v, G[u].push_back(v), G[v].push_back(u);

    std::vector<i64> inc(n + 1), dec(n + 1), done(n + 1);
    auto dfs = [&](auto &&self, int u, int f) -> void {
        if (f) G[u].erase(std::find(G[u].begin(), G[u].end(), f));
        std::vector<i64> I, D;
        for (int v : G[u]) self(self, v, u), done[u] += done[v], I.push_back(inc[v]), D.push_back(dec[v]);
        if (f) G[u].push_back(f);
        std::sort(I.begin(), I.end());
        std::sort(D.begin(), D.end());
        if (I.size() > 1) {
            inc[u] = I[static_cast<int>(I.size()) - 2], a[u] += inc[u];
            I = {I.back() - inc[u]};
        }
        if (D.size() > 1) {
            dec[u] = D[static_cast<int>(D.size()) - 2], a[u] -= dec[u];
            D = {D.back() - dec[u]};
        }
        if (a[u] >= 0) {
            dec[u] += a[u];
            if (!D.empty() && D.back() > a[u]) done[u] += D.back() - a[u];
            if (!I.empty()) done[u] += I.back();
        } else {
            inc[u] += a[u] = -a[u];
            if (!I.empty() && I.back() > a[u]) done[u] += I.back() - a[u];
            if (!D.empty()) done[u] += D.back();
        }
    };
    dfs(dfs, 1, 0);

    // for (int r = 1; r <= n; ++r) {
    //     // if (r != 7) continue;
    //     for (int i = 1; i <= n; ++i) done[i] = inc[i] = dec[i] = 0;
    //     a = copy;
    //     dfs(dfs, r, 0);
    //     std::cerr << r << ' ' << done[r] + inc[r] + dec[r] << std::endl;
    //     // for (int i = 1; i <= n; ++i) {
    //     //     std::cerr << i << ' ' << done[i] << ' ' << inc[i] << ' ' << dec[i] << std::endl;
    //     // }
    // }

    std::cout << done[1] + inc[1] + dec[1] << '\n';
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
    int T_T = 1;
    for (std::cin >> T_T; T_T--; Main());
}

/*
1
7
1 -1 -2 0 1 2 4
1 2
1 3
1 4
1 5
1 6
1 7
*/

/*
1
7
0 1 -1 2 -2 3 -3
1 2
1 3
1 4
1 5
1 6
1 7
*/