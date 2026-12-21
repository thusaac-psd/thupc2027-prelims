#include <bits/stdc++.h>
// #define PRINT oidfoadfjodf
// #define DEBUG daofoiamfdoqef
#define DEL iosfnuaoaofae
using namespace std;
const int N = 2005, mod = 1e9 + 7, inf = 0x3f3f3f3f;
int fac[N], ifac[N], inv[N];
inline void add(int &x, int y) {
    x += y;
    if(x >= mod) x -= mod;
}
inline int pls(int x, int y) {
    x += y;
    if(x >= mod) x -= mod;
    return x;
}
inline int ksm(int x, int y) {
    int res = 1;
    while(y) {
        if(y & 1) res = 1ll * res * x % mod;
        x = 1ll * x * x % mod, y >>= 1;
    }
    return res;
}
inline void init(int n) {
    fac[0] = 1;
    for(int i = 1; i <= n; i++) fac[i] = 1ll * fac[i - 1] * i % mod;
    ifac[n] = ksm(fac[n], mod - 2);
    for(int i = n - 1; ~i; i--) ifac[i] = 1ll * ifac[i + 1] * (i + 1) % mod;
    inv[0] = inv[1] = 1;
    for(int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
}
int T, k, n, a[N], f[N], g[N], dep[N];
int lim, aa[N], tot, nf[N], ng[N], buc[N][N], mul[N], ok[N], ans;
// f : start
// g : end
vector<int> G[N], subt[N];
inline void DFS(int x, int ff, int u, int d) {
    if(-d * 2 == k) {
        ok[x] = 1;
        buc[u][a[x]]++;
        return ;
    }
    for(int y : G[x]) if(y ^ ff) {
        DFS(y, x, d == 0 ? y : u, d + 1);
    }
}
inline bool chk(int x, int y, int d) {
    return abs(aa[a[x]] - aa[a[y]]) == d + k;
}
inline int find(int z) {
    int p = lower_bound(aa + 1, aa + tot + 1, z) - aa;
    if(p > tot || aa[p] != z) return -1;
    return p;
}
inline void dfs(int x, int ff) {
    for(auto it = G[x].begin(); it != G[x].end(); it++) if((*it) == ff) {
        G[x].erase(it); break ;
    }
    dep[x] = dep[ff] + 1, subt[x].emplace_back(x);
    f[x] = g[x] = 1;
    vector<int> vec = G[x]; vec.emplace_back(x); vec.emplace_back(ff), G[x].emplace_back(ff);
    for(int y : G[x]) if(y ^ ff) {
        dfs(y, x);
    }
    for(int u : vec) {
        for(int i = 1; i <= tot; i++) buc[u][i] = 0;
    }
    for(int i = 1; i <= n; i++) ok[i] = 0;
    DFS(x, 0, x, 0);
    for(int i = 1; i <= tot; i++) mul[i] = 1;
    for(int u : vec) {
        for(int i = 1; i <= tot; i++) {
            mul[i] = 1ll * mul[i] * (buc[u][i] + 1) % mod;
        }
    }
    int siz = vec.size();
    vector<int> v1, v2;
    for(int i = 0; i < siz; i++) {
        if(vec[i] != ff) {
            int u = vec[i];
            v2 = subt[u];
            for(int i = 1; i <= tot; i++) {
                mul[i] = 1ll * mul[i] * inv[buc[u][i] + 1] % mod;
            }
            for(int u : v1) for(int v : v2) {
                if(a[u] <= a[v]) {
                    if(ok[v] && chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        // add(nf[v], f[u]);
                        nf[v] = (nf[v] + 1ll * f[u] * f[v]) % mod;
                    }
                }
                if(a[v] < a[u]) {
                    if(ok[u] && chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        // add(nf[u], f[v]);
                        nf[u] = (nf[u] + 1ll * f[v] * f[u]) % mod;
                    }
                }
                if(a[u] >= a[v]) {
                    if(ok[v] && chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        // add(ng[v], g[u]);
                        ng[v] = (ng[v] + 1ll * g[u] * g[v]) % mod;
                    }
                }
                if(a[u] < a[v]) {
                    if(ok[u] && chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        // add(ng[u], g[v]);
                        ng[u] = (ng[u] + 1ll * g[u] * g[v]) % mod;
                    }
                }
                if(a[u] < a[v]) {
                    if(chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        int o = -lim + dep[u] - dep[x] + aa[a[u]];
                        // if(u == 2 && v == 7) {
                        //     cerr << "need " << o << '\n';
                        //     cerr << "gdb " << lim << ' ' << dep[u] - dep[x] << ' ' << aa[a[u]] << '\n';
                        // }
                        if(aa[a[u]] <= o && o <= aa[a[v]]) ;
                        else o = -inf;
                        o = lim == -1 ? -1 : find(o);
                        int V = 1ll * f[u] * g[v] % mod;
                        // cerr << "debug " << u << ' ' << v << ' ' << V << '\n';
                        if(o != -1 && a[u] < o && o < a[v]) {
                            V = 1ll * V * mul[o] % mod;
                            // if(o != -1 && o == a[u]) V = 1ll * V * inv[buc[ff][o] + 1] % mod;
                        }
                        // cerr << "debug " << u << ' ' << v << ' ' << V << '\n';
                        #ifdef DEBUG
                        if(V) cerr << u << ' ' << v << ' ' << f[u] << ' ' << g[v] << ' ' << V << '\n';
                        #endif
                        add(ans, V);
                        // if(u == 3 && v == 4) {
                        //     cerr << "debug " << f[u] << ' ' << g[v] << ' ' << V << ' ' << o << '\n';
                        // }
                    }
                }
                if(a[u] > a[v]) {
                    if(chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        int o = -lim + dep[v] - dep[x] + aa[a[v]];
                        // if(u == 2 && v == 4) {
                        //     cerr << "need " << o << '\n';
                        //     cerr << lim << ' ' << dep[v] - dep[x] << ' ' << aa[a[v]] << '\n';
                        // }
                        if(aa[a[v]] <= o && o <= aa[a[u]]) ;
                        else o = -inf;
                        o = lim == -1 ? -1 : find(o);
                        int V = 1ll * f[v] * g[u] % mod;
                        if(o != -1 && a[v] < o && o < a[u]) {
                            V = 1ll * V * mul[o] % mod;
                            // if(o != -1 && o == a[v]) V = 1ll * V * inv[buc[ff][o] + 1] % mod;
                        }
                        #ifdef DEBUG
                        if(V) cerr << v << ' ' << u << ' ' << f[v] << ' ' << g[u] << ' ' << V << '\n';
                        #endif
                        add(ans, V);
                    }
                }
                    
                if(a[u] == a[v]) {
                    // cerr << "debug " << u << ' ' << v << '\n';
                    if(chk(u, v, dep[u] + dep[v] - 2 * dep[x])) {
                        int o = -lim + dep[u] - dep[x] + aa[a[u]];
                    // cerr << "debug " << u << ' ' << v << '\n';
                        // if(u == 2 && v == 7) {
                        //     cerr << "need " << o << '\n';
                        //     cerr << "gdb " << lim << ' ' << dep[u] - dep[x] << ' ' << aa[a[u]] << '\n';
                        // }
                        if(aa[a[u]] <= o && o <= aa[a[v]]) ;
                        else o = -inf;
                        o = lim == -1 ? -1 : find(o);
                        // int V = (1ll * f[u] * g[v] + 1ll * f[v] * g[u] + mod - f[u]) % mod;
                        // int V = (1ll * (g[v] - 1) * f[u] + 1ll * (f[v] - 1) * g[u] + f[u] + g[u]) % mod;
                        // int V = (1ll * f[u] * g[v] + 1ll * f[v] * g[u]) % mod;
                        int V = (1ll * f[u] * (g[v] - 1 + mod) + 1ll * (f[v] - 1 + mod) * g[u] + f[u] + g[u]) % mod;
                        // if(u == 3 && v == 1) {
                        //     cerr << V << '\n';
                        //     cerr << "gdb " << f[u] * g[v] << ' ' <<  1ll * (f[v] - 1 + mod) * g[u] % mod << '\n';
                        // }
                        if(o != -1 && o < a[v]) {
                            V = 1ll * V * mul[o] % mod;
                            if(o != -1 && o == a[u]) V = 1ll * V * inv[buc[ff][o] + 1] % mod;
                        }
                        #ifdef DEBUG
                        if(V) cerr << u << ' ' << v << ' ' << f[u] << ' ' << g[v] << ' ' << V << '\n';
                        #endif
                        add(ans, V);
                        // if(u == 3 && v == 4) {
                        //     cerr << "debug " << f[u] << ' ' << g[v] << ' ' << V << ' ' << o << '\n';
                        // }
                    }
                }
            }
            for(int u : v2) {
                v1.emplace_back(u);
            }
            v2.clear();
            for(int u : v1) {
                add(f[u], nf[u]), add(g[u], ng[u]);
                nf[u] = ng[u] = 0;
            }
            // if(x == 1) {
            //     cerr << "debug " << i << ' ' << vec[i] << ' ' << f[2] << '\n';
            // }
        }
        // if(x == 1) {
        //     cerr << "debug " << i << ' ' << vec[i] << ' ' << f[2] << '\n';
        // }
    }
    subt[x] = v1;
    // cerr << "x = " << x << ", ans = " << ans << '\n';
    // for(int u : subt[x]) {
    //     cerr << "dp[" << u << "] = (" << f[u] << ", " << g[u] << ")\n";
    // }
    #ifdef DEL
    for(int i = 1; i <= tot; i++) {
        int f0 = 1, f1 = 0, f2 = 0, f3 = 0;
        int g0, g1, g2, g3;
        for(int u : vec) {
            g0 = f0;
            g1 = (1ll * f0 * buc[u][i] + f1) % mod;
            g2 = (1ll * f1 * buc[u][i] + f2) % mod;
            g3 = (1ll * (f2 + f3) * buc[u][i] + f3) % mod;
            f0 = g0, f1 = g1, f2 = g2, f3 = g3;
        }
        // cerr << x << ' ' << i << ' ' << f3 << '\n';
        add(ans, mod - f3);
    }
    #endif
}
inline void Dfs(int x, int ff, int u, int d) {
    if(abs(a[x] - a[u]) == d + k && x < u && a[x] == a[u]) {
        // cerr << x << ' ' << u << '\n';
        add(ans, mod - 1);
    }
    // cerr << x << ' ' << u << ' ' << d << ' ' << OK[x][u] << '\n';
    for(int y : G[x]) if(y ^ ff) Dfs(y, x, u, d + 1);
}
inline void solve() {
    scanf("%d%d", &n, &k);
    if(k <= 0 && k % 2 == 0) lim = -(k / 2);
    else lim = -1;
    for(int i = 1, x, y; i < n; i++) {
        scanf("%d%d", &x, &y);
        G[x].emplace_back(y), G[y].emplace_back(x);
    }
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]), aa[++tot] = a[i];
    #ifdef PRINT
    cerr << n << ' ' << k << '\n';
    for(int i = 1; i <= n; i++) for(int j : G[i]) if(i > j) cerr << j << ' ' << i << '\n';
    for(int i = 1; i <= n; i++) cerr << a[i] << ' ';cerr << "\n\n";
    #endif
    sort(aa + 1, aa + tot + 1), tot = unique(aa + 1, aa + tot + 1) - aa - 1;
    for(int i = 1; i <= n; i++) a[i] = lower_bound(aa + 1, aa + tot + 1, a[i]) - aa;
    ans = n;
    dfs(1, 0);
    // cerr << ans << '\n';
    #ifdef DEL
    for(int i = 1; i <= n; i++) Dfs(i, 0, i, 0);
    #endif
    printf("%d\n", ans);
}
inline void clr() {
    for(int i = 1; i <= n; i++) {
        f[i] = g[i] = 0;
        G[i].clear();
        subt[i].clear();
    }
    ans = tot = 0;
}
int main() {
    // freopen("data.in", "r", stdin);
    // freopen("code.out", "w", stdout);
    init(N - 1);
    scanf("%d", &T);
    while(T--) {
        solve(), clr();
    }
    return 0;
}