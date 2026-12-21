#pragma GCC optimize("Ofast")

#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

int main() {
    static const long long M = 100000000000ll, shift = 10000000000ll;
    static const long long mod = 1000000007;
    static const int maxn = 2010;
    int t;
    scanf("%d", &t);
    while (t--) {
        static int n, k;
        scanf("%d %d", &n, &k);
        static vector<int> G[maxn];
        static long long a[maxn];
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d %d", &u, &v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for (int i = 1; i <= n; i++) scanf("%lld", a + i);
        static int dep[maxn];
        static long long f[maxn][3], ans;
        static gp_hash_table<long long, int> col[maxn];
        for (int i = 1; i <= n; i++) col[i].clear();
        function<void(int, int, int, int)> pdfs = [&pdfs](int u, int fa, int rt, int dep) {
            col[rt][dep * M + a[u]] = 1;
            for (int i : G[u])
                if (i != fa)
                    pdfs(i, u, rt, dep + 1);
        };
        for (int i = 1; i <= n; i++) pdfs(i, 0, i, 0);
        static vector<int> vec[maxn];
        static gp_hash_table<long long, long long> g[maxn], h[maxn];
        static auto abs = [](long long x) { return x > 0 ? x : -x; };
        function<void(int, int)> dfs = [&dfs](int u, int fa) {
            vec[u] = { u };
            f[u][0] = f[u][1] = f[u][2] = 0, g[u].clear(), h[u].clear();
            f[u][0] = 1, h[u][dep[u] * M + (a[u] + shift)]++;
            auto check = [u](int x, int y, int d) {
                return (!d || (d == 1 && a[y] <= a[x]) || (d == 2 && a[y] >= a[x])) &&
                       abs(a[y] - a[x]) == dep[x] + dep[y] - dep[u] * 2 + k;
            };
            for (int i : G[u])
                if (i != fa) {
                    dep[i] = dep[u] + 1;
                    dfs(i, u);
                    static long long nf[maxn][3];
                    gp_hash_table<long long, long long> ng, nh;
                    for (int x : vec[u])
                        for (int d = 0; d < 3; d++) nf[x][d] = f[x][d];
                    for (int x : vec[i])
                        for (int d = 0; d < 3; d++) nf[x][d] = f[x][d];
                    for (int x : vec[u])
                        for (int y : vec[i]) {
                            bool fL = 0, fR = 0;
                            long long idL, idR;
                            long long toL = 0, toR = 0;
                            {
                                long long nd2 = a[y] - a[x] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                if (nd2 % 2 == 0) {
                                    long long nd = nd2 / 2, nx = a[x] + nd + (dep[x] - dep[u]) + k;
                                    if (nd >= 0 && nd < n && a[x] <= nx && nx <= a[y] &&
                                        col[u][nd * M + nx]) {
                                        fL = 1, idL = (nd + dep[u]) * M + nx + shift;
                                    }
                                }
                            }
                            {
                                long long nd2 = a[x] - a[y] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                if (nd2 % 2 == 0) {
                                    long long nd = nd2 / 2, nx = a[y] + nd + (dep[y] - dep[u]) + k;
                                    if (nd >= 0 && nd < n && a[y] <= nx && nx <= a[x] &&
                                        col[u][nd * M + nx]) {
                                        fR = 1, idR = (nd + dep[u]) * M + nx + shift;
                                    }
                                }
                            }
                            if (check(x, y, 0) && check(y, x, 0)) {
                                (ans += f[x][0] * f[y][0]) %= mod;
                                if (a[x] == a[y] && dep[x] == dep[y])
                                    (nf[x][0] += f[x][0] * f[y][0]) %= mod;
                                else if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][0] * f[y][0]) %= mod;
                                else if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][0] * f[y][0]) %= mod;
                                else if (fL) {
                                    (toL += f[x][0] * f[y][0]) %= mod;
                                } else if (fR) {
                                    (toR += f[x][0] * f[y][0]) %= mod;
                                }
                            }
                            if (check(x, y, 1) && check(y, x, 0)) {
                                (ans += f[x][1] * f[y][0]) %= mod;
                                if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][1] * f[y][0]) %= mod;
                                else if (fR) {
                                    (toR += f[x][1] * f[y][0]) %= mod;
                                }
                            }
                            if (check(x, y, 0) && check(y, x, 1)) {
                                (ans += f[x][0] * f[y][1]) %= mod;
                                if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][0] * f[y][1]) %= mod;
                                else if (fL) {
                                    (toL += f[x][0] * f[y][1]) %= mod;
                                }
                            }
                            if (check(x, y, 2) && check(y, x, 0)) {
                                (ans += f[x][2] * f[y][0]) %= mod;
                                if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][2] * f[y][0]) %= mod;
                                else if (fL) {
                                    (toL += f[x][2] * f[y][0]) %= mod;
                                }
                            }
                            if (check(x, y, 0) && check(y, x, 2)) {
                                (ans += f[x][0] * f[y][2]) %= mod;
                                if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][0] * f[y][2]) %= mod;
                                else if (fR) {
                                    (toR += f[x][0] * f[y][2]) %= mod;
                                }
                            }
                            if (check(x, y, 1) && check(y, x, 2)) {
                                (ans += f[x][1] * f[y][2]) %= mod;
                                if (fR) {
                                    (toR += f[x][1] * f[y][2]) %= mod;
                                }
                            }
                            if (check(x, y, 2) && check(y, x, 1)) {
                                (ans += f[x][2] * f[y][1]) %= mod;
                                if (fL)
                                    (toL += f[x][2] * f[y][1]) %= mod;
                            }
                            if (toL)
                                (ng[idL] += toL) %= mod, (ans -= toL) %= mod;
                            if (toR)
                                (ng[idR] += toR) %= mod, (ans -= toR) %= mod;
                        }
                    for (auto p : g[u]) (ng[p.first] += p.second * (1 + h[i][p.first])) %= mod;
                    for (auto p : g[i])
                        if (p.first - 2 * M >= 0 &&
                            col[u][abs(p.first / M - 2 - dep[u]) * M + p.first % M - shift])
                            (ng[p.first - 2 * M] += p.second * (1 + h[u][p.first - 2 * M])) %= mod;
                        else
                            (ans += p.second) %= mod;
                    assert(ng.size() <= n);
                    gp_hash_table<long long, int> S;
                    for (auto p : h[u]) (nh[p.first] += p.second) %= mod, S[p.first] = 1;
                    for (auto p : h[i]) (nh[p.first] += p.second) %= mod, S[p.first] = 1;
                    for (auto id : S) {
                        auto d = id.first / M;
                        if (2 * (d - dep[u]) + k == 0)
                            (nh[id.first] += h[u][id.first] * h[i][id.first]) %= mod;
                    }
                    for (int v : vec[i]) vec[u].push_back(v);
                    for (int v : vec[u])
                        for (int d = 0; d < 3; d++) f[v][d] = nf[v][d];
                    g[u] = move(ng), h[u] = move(nh);
                }
            return;
        };
        int rt = min(1, n);
        ans = n, dfs(rt, 0);
        for (auto p : g[rt]) (ans += p.second) %= mod;
        printf("%lld\n", (ans + mod) % mod);
    }
}
