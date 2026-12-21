#include <bits/stdc++.h>
using namespace std;
#define int long long
#define op(x) ((x) ? ((x) > 0 ? 1 : -1) : 0)
const int MOD(1e9+7);
#define MAXN 2005
#define MAXK 13
typedef pair<int, int> pii;

int t, n, k, ans, p; int a[MAXN], b[MAXN], f[MAXN], g[MAXN], h[MAXN], dep[MAXN], rt[MAXN], fp[MAXN], gp[MAXN], hp[MAXN];
vector<int> e[MAXN]; bool vis[MAXN];

namespace sol1{
    int dep[MAXN][MAXN];
    void dfs(int x, int f, int rt){dep[rt][x] = dep[rt][f]+1; for (auto v: e[x]) if (v ^ f) dfs(v, x, rt);}
    void sol(){
        for (int i(1); i<=n; ++i) dfs(i, 0, i); int ans(n);
        for (int i(1); i<=n; ++i) for (int j(i+1); j<=n; ++j) ans += abs(b[i]-b[j]) == dep[i][j]+k-1;
        cout << ans << '\n';
    }
}

void dfs0(int x, int f){dep[x] = dep[f]+1; for (auto v: e[x]) if (v ^ f) dfs0(v, x);}
namespace Seg{
    int ct; struct Node{int ls, rs, mul, tr0, tr1;}tr[MAXN*MAXK];
    void mod(int &p, int l, int r, int x, int a, int b){
        if (!p) p = ++ct, tr[p].mul = 1; (tr[p].tr0 += a) %= MOD; (tr[p].tr1 += b) %= MOD; if (l == r) return; int mid((l+r)>>1);
        if (x <= mid) mod(tr[p].ls, l, mid, x, a, b); else mod(tr[p].rs, mid+1, r, x, a, b);
    }
    void addtg(int p, int k){if (p) (tr[p].mul *= k) %= MOD, tr[p].tr1 = (tr[p].tr1*k+tr[p].tr0*(k+MOD-1)) % MOD;}
    void push_down(int p){for (; tr[p].mul^1; tr[p].mul=1) addtg(tr[p].ls, tr[p].mul), addtg(tr[p].rs, tr[p].mul);}
    int meg(int x, int y, int l, int r, int fs, int gs){
        if (!x || !y){addtg(x|y, ((x ? gs : fs)+1)%MOD); return x | y;} push_down(x); push_down(y);
        if (l == r){
            int px(tr[x].tr0), py(tr[x].tr1);
            (tr[x].tr0 *= tr[y].tr0) %= MOD; tr[x].tr1 = (px*(tr[y].tr1+gs+1)+tr[y].tr0*(py+fs+1))%MOD; return x;}
        int mid((l+r)>>1);
        tr[x].ls = meg(tr[x].ls, tr[y].ls, l, mid, (fs+tr[tr[x].rs].tr0+tr[tr[x].rs].tr1)%MOD, (gs+tr[tr[y].rs].tr0+tr[tr[y].rs].tr1)%MOD);
        tr[x].rs = meg(tr[x].rs, tr[y].rs, mid+1, r, fs, gs);
        tr[x].tr0 = (tr[tr[x].ls].tr0+tr[tr[x].rs].tr0)%MOD; tr[x].tr1 = (tr[tr[x].ls].tr1+tr[tr[x].rs].tr1)%MOD;
        return x;
    }
    pii meg(const pii &a, const pii &b){return {(a.first+b.first)%MOD, (a.second+b.second)%MOD};}
    pii qry(int p, int l, int r, int L, int R){
        if (L > R || !p) return {0, 0}; if (L <= l && r <= R) return {tr[p].tr0, tr[p].tr1}; int mid((l+r)>>1); pii res(0, 0); push_down(p);
        if (L <= mid) res = meg(res, qry(tr[p].ls, l, mid, L, R)); if (R > mid) res = meg(res, qry(tr[p].rs, mid+1, r, L, R)); return res;
    }
    void clr(){for (int i(1); i<=ct; ++i) tr[i] = {0, 0, 0, 0, 0}; ct = 0;}
}

void dfs1(int x, int f, int *dp, int *dpf){
    rt[x] = dpf[x] = 0; if (vis[x]) Seg::mod(rt[x], 1, n, abs(a[x])-k, 1, 0);
    for (auto v: e[x]) if (v ^ f) dfs1(v, x, dp, dpf), rt[x] = Seg::meg(rt[x], rt[v], 1, n, 0, 0);
    dp[x] = (Seg::tr[rt[x]].tr0+Seg::tr[rt[x]].tr1)%MOD;
    if (dep[f] == p && dep[f] >= 1 && vis[f] && a[x]) dpf[x] = Seg::qry(rt[x], 1, n, 1, abs(a[x])-k-1).first;
}

void sol(int x){
    for (int i(1); i<=n; ++i) a[i] = b[i]-b[x], vis[i] = 0; p = -k/2; dfs0(x, 0);
    for (int i(x+1); i<=n; ++i) vis[i] = a[i] > 0 && dep[i] == abs(a[i])-k; dfs1(x, 0, f, fp); Seg::clr();
    for (int i(x+1); i<=n; ++i) vis[i] = a[i] < 0 && dep[i] == abs(a[i])-k; dfs1(x, 0, g, gp); Seg::clr();
    for (int i(x+1); i<=n; ++i) vis[i] = a[i] == 0 && dep[i] == abs(a[i])-k; dfs1(x, 0, h, hp); Seg::clr();
    for (int i(1); i<=n; ++i){
        if (i != x && dep[i] == p){
            for (auto op: {0, 1}) if (!op || dep[i] == abs(a[i])-k){
                int rsf(0), rsg(0), rsh(1); int dp[2][2], gdp[2][2]; memset(dp, 0, sizeof(dp)); dp[0][0] = 1;
                for (auto j: e[i]) if (dep[j] > dep[i]){
                    int tf(f[j]), tg(g[j]), th(h[j]);
                    if (op(a[i]) == op(a[j]) && op){
                        int rs((a[i] ? (a[i] > 0 ? fp : gp) : hp)[j]); ((a[i] ? (a[i] > 0 ? tf : tg) : th) += rs) %= MOD;
                    }
                    memset(gdp, 0, sizeof(gdp));
                    for (auto x: {0, 1}) for (auto y: {0, 1}){
                        if (!x) (gdp[x|1][y] += dp[x][y]*tf) %= MOD; if (!y) (gdp[x][y|1] += dp[x][y]*tg) %= MOD; (gdp[x][y] += dp[x][y]*(th+1)) %= MOD;
                    }
                    memcpy(dp, gdp, sizeof(dp));
                    (rsh *= th+1) %= MOD; (rsf += tf) %= MOD; (rsg += tg) %= MOD;
                }
                int res((dp[0][0]+dp[1][0]+dp[0][1]+dp[1][1])%MOD); (res += MOD-(rsh+rsf+rsg)%MOD) %= MOD; (ans += res) %= MOD;
            }
        }
        if (i == x){
            int rsf(0), rsg(0), rsh(1); int dp[2][2], gdp[2][2]; memset(dp, 0, sizeof(dp)); dp[0][0] = 1;
            for (auto j: e[i]) if (dep[j] > dep[i]){
                int tf(f[j]), tg(g[j]), th(h[j]);
                memset(gdp, 0, sizeof(gdp));
                for (auto x: {0, 1}) for (auto y: {0, 1}){
                    if (!x) (gdp[1][y] += dp[x][y]*tf) %= MOD; if (!y) (gdp[x][1] += dp[x][y]*tg) %= MOD; (gdp[x][y] += dp[x][y]*(th+1)) %= MOD;
                    // if (!y) cerr << gdp[1][0] << ' ' << x << '\n';
                }
                memcpy(dp, gdp, sizeof(dp));
                // cerr << dp[0][0] << ' ' << dp[1][0] << ' ' << dp[1][1] << ' ' << dp[0][1] << '\n';
            }
            // cerr << g[3] << ' ' << h[3] << ' ' << g[2] << ' ' << h[2] << '\n';
            int res((dp[0][0]+dp[1][0]+dp[0][1]+dp[1][1])%MOD); (ans += res) %= MOD;
            // cerr << dp[0][0] << ' ' << dp[1][0] << ' ' << dp[0][1] << ' ' << dp[1][1] << '\n';
        }
    }
    // cerr << f[2] << '\n';
    // cerr << ans << '\n';
}

signed main(){
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0); dep[0] = -1;

    for (cin >> t; t; --t){
        cin >> n >> k; for (int i(1), u, v; i<n; ++i) cin >> u >> v, e[u].push_back(v), e[v].push_back(u); for (int i(1); i<=n; ++i) cin >> b[i];
        if (k & 1) sol1::sol();
        else{
            for (int i(1); i<=n; ++i) sol(i); cout << ans << '\n'; ans = 0;
            // sol(1); cout << ans << '\n';
        }
        for (int i(1); i<=n; ++i) e[i].clear();
    }

    return 0;
}