#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2000005;
const int MAXM = 4000005;
const int NEG = -(1LL << 60);
int n, ec;
int a[MAXN], head[MAXN], to[MAXM], nxt[MAXM];
int fa[MAXN], ord[MAXN];
long long f[MAXN];
void addEdge(int u, int v) {
    to[ec] = v;
    nxt[ec] = head[u];
    head[u] = ec++;
}
signed main() {
	int T;
    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; i++) cin >> a[i];ec = 0;
        for (int i = 1; i <= n; i++) head[i] = -1;
        for (int i = 1; i < n; i++) {
        	int u,v;
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        int tot = 0;
        ord[++tot] = 1;
        fa[1] = 0;
        for (int i = 1; i <= tot; i++) {
            int v = ord[i];
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (w == fa[v]) continue;
                fa[w] = v;
                ord[++tot] = w;
            }
        }
        long long ans = 0;
        for (int i = n; i >= 1;i --) {
            int v = ord[i];
            int av = abs(a[v]);
            int fv = 2 * av;
            int g1 = NEG, g2 = NEG;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int c = to[e];
                if (fa[c] != v) continue;
                int g = abs(a[v] - a[c]) + f[c] - abs(a[c]);
                if (av + g > fv) fv = av + g;
                if (g > g1) {
                    g2 = g1;
                    g1 = g;
                } else if (g > g2) g2 = g;
            }
            f[v] = fv;
            if (fv > ans) ans = fv;
            if (g2 != NEG) ans = max(ans, g1 + g2);
        }
		cout << ans / 2 << endl;
    }
}