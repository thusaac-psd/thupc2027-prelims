#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 2000005;

static int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], ec;
static int par[MAXN], ord[MAXN], stk[MAXN];
static ll a[MAXN], B1[MAXN], B2[MAXN];
static char vis[MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
        for (int i = 1; i <= n; i++) { head[i] = -1; vis[i] = 0; }
        ec = 0;
        for (int i = 1; i < n; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
            to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
        }
        int top = 0, num = 0;
        stk[top++] = 1; vis[1] = 1; par[1] = 0;
        while (top) {
            int v = stk[--top];
            ord[++num] = v;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (!vis[w]) { vis[w] = 1; par[w] = v; stk[top++] = w; }
            }
        }
        ll res = 0;
        for (int i = n; i >= 1; i--) {
            int v = ord[i];
            ll b1 = 0, b2 = 0;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int c = to[e];
                if (c == par[v]) continue;
                ll x = B1[c], y = B2[c];
                if (x > b1) { b2 = b1; b1 = x; }
                else if (x > b2) { b2 = x; }
                if (y > b1) { b2 = b1; b1 = y; }
                else if (y > b2) { b2 = y; }
            }
            if (v == 1) {
                ll X = b2 > 0 ? b2 : 0;
                res = a[1] > 0 ? a[1] : -a[1];
                res += 2 * X;
                for (int e = head[1]; e != -1; e = nxt[e]) {
                    int c = to[e];
                    if (B1[c] > X) res += B1[c] - X;
                    if (B2[c] > X) res += B2[c] - X;
                }
                break;
            }
            int p = par[v];
            ll ap = a[p] > 0 ? a[p] : 0, an = a[p] < 0 ? -a[p] : 0;
            ll vp = a[v] > 0 ? a[v] : 0, vn = a[v] < 0 ? -a[v] : 0;
            ll c1 = ap - vp, c2 = an - vn;
            ll mn = c1 < c2 ? c1 : c2, mx = c1 < c2 ? c2 : c1;
            B1[v] = (b1 > 0 ? b1 : 0) - mn;
            B2[v] = (b2 > 0 ? b2 : 0) - mx;
        }
        printf("%lld\n", res);
    }
    return 0;
}