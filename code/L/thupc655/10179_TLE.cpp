#include <bits/stdc++.h>
using namespace std;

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
        static unordered_set<long long> all;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d %d", &u, &v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        all.clear();
        for (int i = 1; i <= n; i++) scanf("%lld", a + i), all.insert(a[i]);
        static int dep[maxn];
        static long long f[maxn][3], ans;
        static unordered_map<long long, long long> g[maxn], h[maxn];
        function<vector<int>(int, int)> dfs = [&dfs](int u, int fa) {
            vector<int> vec = { u };
            f[u][0] = f[u][1] = f[u][2] = 0, g[u].clear(), h[u].clear();
            f[u][0] = 1, h[u][dep[u] * M + (a[u] + shift)]++;
            auto check = [u](int x, int y, int d) {
                return abs(a[y] - a[x]) == dep[x] + dep[y] - dep[u] * 2 + k &&
                       (!d || (d == 1 && a[y] <= a[x]) || (d == 2 && a[y] >= a[x]));
            };
            for (int i : G[u])
                if (i != fa) {
                    // printf("??? %d %d\n", u, i);
                    dep[i] = dep[u] + 1;
                    auto son = dfs(i, u);
                    // if (u == 10) {
                    //     for (auto p : g[u])
                    //         printf("GGGGGGGG before%d %d %lld %lld %lld\n", u, i, p.first / M, p.first % M - shift, p.second);
                    // }
                    static long long nf[maxn][3];
                    unordered_map<long long, long long> ng, nh;
                    for (int x : vec)
                        for (int d = 0; d < 3; d++) nf[x][d] = f[x][d];
                    for (int x : son)
                        for (int d = 0; d < 3; d++) nf[x][d] = f[x][d];
                    for (int x : vec)
                        for (int y : son) {
                            if (check(x, y, 0) && check(y, x, 0)) {
                                (ans += f[x][0] * f[y][0]) %= mod;
                                // if (y == 7)
                                //     printf("!!! 0 %d %d %d\n", x, f[x][0], f[y][0]);
                                if (a[x] == a[y] && dep[x] == dep[y])
                                    (nf[x][0] += f[x][0] * f[y][0]) %= mod;
                                else if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][0] * f[y][0]) %= mod;
                                else if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][0] * f[y][0]) %= mod;
                                else if (a[x] < a[y]) {
                                    long long nd2 =
                                        a[y] - a[x] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[x] + nd + (dep[x] - dep[u]) + k;
                                        if (nd >= 0 && a[x] <= nx && nx <= a[y] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][0] * f[y][0]) %= mod;
                                            (ans -= f[x][0] * f[y][0]) %= mod;
                                            // if (y == 7) printf("!!!!!! 0 %d\n", x);
                                        }
                                    }
                                } else if (a[x] > a[y]) {
                                    long long nd2 =
                                        a[x] - a[y] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[y] + nd + (dep[y] - dep[u]) + k;
                                        if (nd >= 0 && a[y] <= nx && nx <= a[x] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][0] * f[y][0]) %= mod;
                                            (ans -= f[x][0] * f[y][0]) %= mod;
                                        }
                                    }
                                }
                            }
                            if (check(x, y, 1) && check(y, x, 0)) {
                                (ans += f[x][1] * f[y][0]) %= mod;
                                // if (y == 7)
                                //     printf("!!! 1 %d %d %d\n", x, f[x][1], f[y][0]);
                                if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][1] * f[y][0]) %= mod;
                                else {
                                    long long nd2 =
                                        a[x] - a[y] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[y] + nd + (dep[y] - dep[u]) + k;
                                        if (nd >= 0 && a[y] <= nx && nx <= a[x] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][1] * f[y][0]) %= mod;
                                            (ans -= f[x][1] * f[y][0]) %= mod;
                                        }
                                    }
                                }
                            }
                            if (check(x, y, 0) && check(y, x, 1)) {
                                (ans += f[x][0] * f[y][1]) %= mod;
                                if (a[x] - dep[x] == a[y] - dep[y])
                                    (nf[a[x] < a[y] ? x : y][1] += f[x][0] * f[y][1]) %= mod;
                                else {
                                    long long nd2 =
                                        a[y] - a[x] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[x] + nd + (dep[x] - dep[u]) + k;
                                        if (nd >= 0 && a[x] <= nx && nx <= a[y] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][0] * f[y][1]) %= mod;
                                            (ans -= f[x][0] * f[y][1]) %= mod;
                                        }
                                    }
                                }
                            }
                            if (check(x, y, 2) && check(y, x, 0)) {
                                (ans += f[x][2] * f[y][0]) %= mod;
                                // if (y == 7)
                                //     printf("!!! 2 %d %d %d\n", x, f[x][2], f[y][0]);
                                if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][2] * f[y][0]) %= mod;
                                else {
                                    long long nd2 =
                                        a[y] - a[x] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[x] + nd + (dep[x] - dep[u]) + k;
                                        if (nd >= 0 && a[x] <= nx && nx <= a[y] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][2] * f[y][0]) %= mod;
                                            (ans -= f[x][2] * f[y][0]) %= mod;
                                        }
                                    }
                                }
                            }
                            if (check(x, y, 0) && check(y, x, 2)) {
                                (ans += f[x][0] * f[y][2]) %= mod;
                                if (a[x] + dep[x] == a[y] + dep[y])
                                    (nf[a[x] > a[y] ? x : y][2] += f[x][0] * f[y][2]) %= mod;
                                else {
                                    long long nd2 =
                                        a[x] - a[y] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                    if (nd2 % 2 == 0) {
                                        long long nd = nd2 / 2, nx = a[y] + nd + (dep[y] - dep[u]) + k;
                                        if (nd >= 0 && a[y] <= nx && nx <= a[x] && all.count(nx)) {
                                            (ng[(nd + dep[u]) * M + nx + shift] += f[x][0] * f[y][2]) %= mod;
                                            (ans -= f[x][0] * f[y][2]) %= mod;
                                        }
                                    }
                                }
                            }
                            if (check(x, y, 1) && check(y, x, 2)) {
                                (ans += f[x][1] * f[y][2]) %= mod;
                                long long nd2 = a[x] - a[y] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                if (nd2 % 2 == 0) {
                                    long long nd = nd2 / 2, nx = a[y] + nd + (dep[y] - dep[u]) + k;
                                    if (nd >= 0 && a[y] <= nx && nx <= a[x] && all.count(nx)) {
                                        (ng[(nd + dep[u]) * M + nx + shift] += f[x][1] * f[y][2]) %= mod;
                                        (ans -= f[x][1] * f[y][2]) %= mod;
                                    }
                                }
                            }
                            if (check(x, y, 2) && check(y, x, 1)) {
                                (ans += f[x][2] * f[y][1]) %= mod;
                                long long nd2 = a[y] - a[x] - (dep[x] - dep[u]) - (dep[y] - dep[u]) - 2 * k;
                                if (nd2 % 2 == 0) {
                                    long long nd = nd2 / 2, nx = a[x] + nd + (dep[x] - dep[u]) + k;
                                    if (nd >= 0 && a[x] <= nx && nx <= a[y] && all.count(nx)) {
                                        (ng[(nd + dep[u]) * M + nx + shift] += f[x][2] * f[y][1]) %= mod;
                                        (ans -= f[x][2] * f[y][1]) %= mod;
                                    }
                                }
                            }
                        }
                    for (auto p : g[u]) (ng[p.first] += p.second * (1 + h[i][p.first])) %= mod;
                    for (auto p : g[i])
                        if (p.first - 2 * M >= 0)
                            (ng[p.first - 2 * M] += p.second * (1 + h[u][p.first - 2 * M])) %= mod;
                        else
                            ans += p.second;
                    unordered_set<long long> S;
                    for (auto p : h[u]) (nh[p.first] += p.second) %= mod, S.insert(p.first);
                    for (auto p : h[i]) (nh[p.first] += p.second) %= mod, S.insert(p.first);
                    for (auto id : S) {
                        auto d = id / M;
                        if (2 * (d - dep[u]) + k == 0)
                            (nh[id] += h[u][id] * h[i][id]) %= mod;
                    }
                    for (int v : son) vec.push_back(v);
                    for (int v : vec)
                        for (int d = 0; d < 3; d++) f[v][d] = nf[v][d];
                    g[u] = move(ng), h[u] = move(nh);
                }
            // for (int v : vec)
            //     for (int d = 0; d < 3; d++)
            //         if (f[v][d] != 0)
            //             printf("f %d %d %d %lld\n", u, v, d, f[v][d]);
            // for (auto p : g[u])
            //     printf("g %d %lld %lld %lld\n", u, p.first / M, p.first % M - shift, p.second);
            // for (auto p : h[u])
            //     printf("h %d %lld %lld %lld\n", u, p.first / M, p.first % M - shift, p.second);
            // printf("??? ans %d %lld\n", u, ans);
            return vec;
        };
        int rt = min(1, n);
        ans = n, dfs(rt, 0);
        for (auto p : g[rt]) (ans += p.second) %= mod;
        printf("%lld\n", (ans + mod) % mod);
    }
}
