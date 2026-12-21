/*
如果 S 不是一条链，那么一定是不合法的，哪怕在考虑有相等点的情况下
并且这条链如果按 a 的大小关系定向，所有边朝向相同（相等视为任意方向
此时充要条件为相邻两点满足 |a_u-a_v|=dis(u,v)+k
*/
#include <cstdint>
#include <cstring>
#include <iostream>
using namespace std;
#define il inline
#define cstex constexpr
#define tmpl template
#define typn typename
#define endl '\n'
using ll = int64_t;
tmpl<int N, int M> struct graph {
    static cstex int XN = N + 10, XM = M + 10; int h[XN], e[XM], ne[XM], idx;
    il void init(int n) { idx = 0, memset(h + 1, 0, sizeof(int) * n); }
    il void added(int u, int v) { ++idx, e[idx] = v, ne[idx] = h[u], h[u] = idx; }
    il void add2ed(int u, int v) { added(u, v), added(v, u); }
};
cstex int N = 2000, XN = N + 10, p = 1e9 + 7;
int T, n, k, a[XN]; graph<N, N << 1> g; int f1[XN], f2[XN], ans;
il void dfst(int rt, int u, int fat, int dep) {
    if (u != rt) {
        if (a[u] >= a[rt] && a[u] - a[rt] == dep + k) (f1[rt] += f1[u]) >= p && (f1[rt] -= p, 0);
        if (a[u] <= a[rt] && a[rt] - a[u] == dep + k) (f2[rt] += f2[u]) >= p && (f2[rt] -= p, 0);
    }
    for (int i = g.h[u]; i; i = g.ne[i]) if (g.e[i] != fat)
        dfst(rt, g.e[i], u, dep + 1);
}
il void dfs(int u, int fat) {
    f1[u] = f2[u] = 1, ++ans;
    for (int i = g.h[u]; i; i = g.ne[i]) if (g.e[i] != fat) {
        dfs(g.e[i], u); int g1 = f1[u], g2 = f2[u]; dfst(u, g.e[i], u, 1);
        ans = (ans + ll(f1[u] + p - g1) * g2 + ll(f2[u] + p - g2) * g1) % p;
    }
}
int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    for (cin >> T; T --> 0; ) {
        cin >> n >> k, ans = 0, g.init(n);
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, g.add2ed(u, v);
        for (int i = 1; i <= n; i++) cin >> a[i];
        dfs(1, 0), cout << ans << endl;
    }
    return 0;
}

