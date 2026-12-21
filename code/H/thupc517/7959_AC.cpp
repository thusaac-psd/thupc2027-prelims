#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e6 + 5;
int T, n, h[N], e[N << 1], ne[N << 1], idx;
int fa[N], q[N];
ll a[N], f[N], g[N];

inline ll rd() {
    ll x = 0, s = 1; char c = getchar();
    while (c < '0' || c > '9') { if (c == '-') s = -1; c = getchar(); }
    while (c >= '0' && c <= '9') x = x * 10 + (c ^ 48), c = getchar();
    return x * s;
}

inline void add(int u, int v) { e[++idx] = v, ne[idx] = h[u], h[u] = idx; }

int main() {
    T = rd();
    while (T--) {
        n = rd(), idx = 0;
        for (int i = 1; i <= n; ++i) a[i] = rd(), h[i] = 0;
        for (int i = 1, u, v; i < n; ++i) u = rd(), v = rd(), add(u, v), add(v, u);

        int hh = 1, tt = 0;
        q[++tt] = 1, fa[1] = 0;
        while (hh <= tt) {
            int u = q[hh++];
            for (int i = h[u]; i; i = ne[i]) {
                int v = e[i];
                if (v != fa[u]) fa[v] = u, q[++tt] = v;
            }
        }

        for (int k = tt; k >= 1; --k) {
            int u = q[k];
            ll s1 = max(0ll, -a[u]), s2 = s1;
            for (int i = h[u]; i; i = ne[i]) {
                int v = e[i];
                if (v == fa[u]) continue;
                ll d = a[u] - a[v];
                ll x = f[v] - max(0ll, d), y = g[v] - min(0ll, d);
                if (x >= s1) s2 = s1, s1 = x; else if (x > s2) s2 = x;
                if (y >= s1) s2 = s1, s1 = y; else if (y > s2) s2 = y;
            }
            g[u] = s1, f[u] = s2;
        }
        printf("%lld\n", f[1] + g[1] + a[1]);
    }
    return 0;
}