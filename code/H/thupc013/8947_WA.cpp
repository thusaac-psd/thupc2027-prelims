#include <bits/stdc++.h>
#define fi first
#define se second
#define int long long
#define pii pair<int, int>
char *p1, *p2, buf[100000];
#define all(x) x.begin(), x.end()
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar(); x *= f;
}
template <typename T> void write(T x) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[40], top(0);
    do Stack[++top] = x % 10; while (x /= 10);
    while (top) putchar(Stack[top--] | 48);
    putchar('\n');
}

const int N = 2000005;
vector<int> e[N];
int n, a[N], ans;

int cf[N], cg[N];
int f[N], g[N], h[N];
void dfs(int u, int fa) {
    cf[u] = cg[u] = 0;
    f[u] = g[u] = h[u] = 0;
    int son = 0;
    vector<pii> wx, wy;
    for (auto v : e[u]) if (v ^ fa) {
        dfs(v, u), son++;
        wx.push_back({f[v], v});
        wy.push_back({g[v], v});
    }
    if (son == 0) {
        if (a[u] > 0) g[u] = a[u];
        if (a[u] < 0) f[u] = -a[u];
        ans += f[u] + g[u];
        return ;
    }
    sort(all(wx)), sort(all(wy));
    int tx = wx.back().fi, ty = wy.back().fi;
    if (son >= 2) {
        int lx = 0, ly = 0;
        for (int i = 0; i < son - 1; i++) {
            ans -= (wx[i].fi - lx) * (son - i - 1), cf[wx[i].se] = lx = wx[i].fi;
            ans -= (wy[i].fi - ly) * (son - i - 1), cg[wy[i].se] = ly = wy[i].fi;
        }
        cf[wx[son - 1].se] = lx, f[u] += lx, tx -= lx;
        cg[wy[son - 1].se] = ly, g[u] += ly, ty -= ly;
    }
    int cur = a[u] + f[u] - g[u];
    if (cur > 0) { // add g
        int d = min(cur, ty); ty -= d;
        cg[wy[son - 1].se] += d;
        g[u] += cur, cur -= d, ans += cur;
    }
    if (cur < 0) { // add f
        int d = min(-cur, tx); tx -= d;
        cf[wx[son - 1].se] += d;
        f[u] += -cur, cur += d, ans += -cur;
    }
    int d = min(tx, ty);
    f[u] += d, g[u] += d;
    cf[wx[son - 1].se] += d;
    cg[wy[son - 1].se] += d;
    for (auto v : e[u]) if (v ^ fa) {
        int d = min({h[v], f[u] - cf[v], g[u] - cg[v]});
        // printf("v = %d h[v] = %d %d %d %d %d\n", v, h[v], f[v], cf[v], g[v], cg[v]);
        ans -= d, h[v] -= d, h[u] += h[v], cf[v] += d, cg[v] += d;
        if (cf[v] <= f[v]) h[u] += f[v] - cf[v];
        if (cg[v] <= g[v]) h[u] += g[v] - cg[v];
    }
    // printf("u = %d (%d, %d, %d) ans = %d\n", u, f[u], g[u], h[u], ans);
}

void solve() {
    read(n);
    for (int i = 1; i <= n; i++) read(a[i]);
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v; read(u), read(v);
        e[u].push_back(v), e[v].push_back(u);
    }
    ans = 0, dfs(1, 0);
    write(ans);
}

signed main() {
    int T; read(T);
    while (T--) solve();
    return 0;
}