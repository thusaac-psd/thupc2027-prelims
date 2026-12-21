//Date: 2026-12-13 12:47:46
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define CLEAR(a, v) memset(a, (v), sizeof(a))
#define pii pair<int, int>
#define fi first
#define se second
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define all(a) a.begin(), a.end()
// char buf[1 << 20], *p1, *p2;
// #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1++)
// inline int rd() {
//     int s = 0, m = 0; char ch = getchar();
//     while(!isdigit(ch)) {if(ch == '-') m = 1; ch = getchar();}
//     while(isdigit(ch)) s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar();
//     return m ? -s : s;
// }
bool MBE;
namespace SOLVER {
const int N = 2005, M = 1e9 + 7;
int qpow(int x, int y = M - 2) {int s = 1; for(; y; y >>= 1, x = x * x % M) if(y & 1) s = s * x % M; return s;}
int n, k, m, a[N], d[N][N], fs[N][N], vis[N], t[N], b[N], c[N], inv[N], ans; vector<int> g[N], tt[N * 2];
void dfs1(int u, int p, int rt) {
    d[rt][u] = d[rt][p] + 1; 
    if(rt == 1) {fs[u][0] = u; rep(j, 1, n) fs[u][j] = fs[p][j - 1];}
    for(int v : g[u]) if(v != p) dfs1(v, u, rt);
}
void dfs2(int u, int p, int rt) {
    tt[d[rt][u]].P(u);
    for(int v : g[u]) if(v != p) {
        dfs2(v, u, rt); int s = 0;
        if(m > 0) {
            for(int x : tt[d[rt][u] + m]) if(vis[x]) s++;
            b[u] = b[u] * (s + 1) % M, c[v] = inv[s + 1];
            tt[d[rt][u] + m].clear();
        }
    }
    if(m == 0) b[u] = vis[u] + 1, tt[d[rt][u]].clear();
}
void dfs3(int u, int p, int rt) {
    c[u] = c[p] * c[u] % M, ans = (ans + b[p] * c[u] % M * (b[u] - 1)) % M;
    b[u] = b[p] * b[u] % M; for(int v : g[u]) if(v != p) dfs3(v, u, rt);
}
void MAIN() {
    cin >> n >> k; ans = 0; rep(i, 1, n + 2) inv[i] = qpow(i), g[i].clear();
    rep(i, 1, n - 1) {int u, v; cin >> u >> v; g[u].P(v), g[v].P(u);}
    rep(i, 1, n) cin >> a[i]; rep(i, 1, n) d[i][0] = -1, dfs1(i, 0, i);
    if(k % 2 != 0 || k > 0) {
        int ans = 0;
        rep(i, 1, n) rep(j, i + 1, n) ans += (abs(a[i] - a[j]) == d[i][j] + k);
        cout << (ans + n + M) % M << '\n'; return;
    }
    m = min(-k / 2, n + 1);
    rep(rt, 1, n) {
        rep(i, 0, n) t[i] = 0, tt[i].clear(), vis[i] = 0, b[i] = c[i] = 1; 
        rep(i, 1, n) if(pii{a[i], i} > pii{a[rt], rt} && abs(a[rt] - a[i]) == d[rt][i] + k) vis[i] = 1;
        dfs2(rt, 0, rt); 
        rep(i, 1, n) if(d[rt][i] < m) b[i] = 1; rep(i, 1, n) if(d[rt][i] <= m) c[i] = 1;
        // cerr << rt << ' ' << ans << endl;
        // rep(i, 1, n) cerr << b[i] << ' '; cerr << endl;
        // rep(i, 1, n) cerr << c[i] << ' '; cerr << endl;
        // rep(i, 1, n) cerr << vis[i] << ' '; cerr << endl;
        dfs3(rt, 0, rt);
        // cerr << ans << " ------------ " << endl;
    }
    cout << (ans + n + M) % M << '\n';
}
}
bool MED;
signed main() {
    // freopen(".in", "r", stdin); freopen(".out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int T = 1; cin >> T; while(T--) SOLVER::MAIN();
    cerr << (&MBE - &MED) / 1024 << " KB, " << 1000 * clock() / CLOCKS_PER_SEC << " ms\n";
    return 0;
}