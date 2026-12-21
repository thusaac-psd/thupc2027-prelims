#include <bits/stdc++.h>
using namespace std;
const int N = 2e6 + 10;
typedef long long ll;
typedef pair<ll, ll> PLL;
#define fi first
#define se second
PLL dp[N];
struct E { int to, nxt; } e[N << 1];
int n, h[N], ecnt, a[N], fa[N], dfn[N], tot;
inline void add(int u, int v) {
    e[ecnt] = {v, h[u]};
    h[u] = ecnt++;
}
void dfs(int u) {
    dfn[++tot] = u;
    for(int i = h[u]; ~i; i = e[i].nxt) {
        int v = e[i].to;
        if(v == fa[u]) continue;
        fa[v] = u;
        dfs(v);
    }
}
inline void sol() {
    ecnt = tot = 0;
    memset(h, -1, sizeof h),
    memset(dp, 0, sizeof dp);
    cin >> n;
    for(int i = 1; i <= n; ++i) cin >> a[i];
    if(n == 1) { cout << abs(a[1]) << '\n'; return; }
    for(int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        add(u, v), add(v, u);
    }
    dfs(1);
    for(int i = n - 1, u; i; --i) {
        u = dfn[i];
        PLL val = {0, 0};
        for(int i = h[u]; ~i; i = e[i].nxt) {
            int v = e[i].to;
            if(v == fa[u]) continue;
            int tmpa = max(0, a[v]) - max(0, a[u]),
               tmpb = max(0, -a[v]) - max(0, -a[u]);
            ll tmp = dp[v].fi + max(tmpa, tmpb);
            if(tmp > val.fi) val.se = val.fi, val.fi = tmp;
            else if(tmp > val.se) val.se = tmp;
            tmp = dp[v].se + min(tmpa, tmpb);
            if(tmp > val.fi) val.se = val.fi, val.fi = tmp;
            else if(tmp > val.se) val.se = tmp;
        }
        dp[u] = val;
    }
    cout << dp[1].fi + dp[1].se + abs(a[1]) << '\n';
}
signed main() {
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int T; cin >> T;
    while(T--) sol();
    return 0;
}
