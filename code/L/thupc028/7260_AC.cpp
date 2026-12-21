#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout)
#define ll long long
#define ld long double
#define il inline
#define pii pair <int, int>
#define fi first
#define se second
#define ls (p << 1)
#define rs (p << 1 | 1)
#define pb push_back
#define popc __builtin_popcount
#define inf 1000000000
#define INF 1000000000000000000
const int N = 2005, mod = 1e9 + 7;
int T, n, k, rt, a[N], id[N], rk[N], de[N], ans, s[N], f[N][N], h[N], mxd[N], son[N]; bool ok[N];
vector <int> g[N];
il int ad(int x, int y) {return (x + y >= mod ? x + y - mod : x + y);}
il void add(int &x, int y) {if ((x += y) >= mod) x -= mod;}
il int ml(int x, int y) {return 1ll * x * y % mod;}
il void mul(int &x, int y) {x = ml(x, y);}
void dfs(int u, int fa)
{
    mxd[u] = de[u] = de[fa] + 1; ok[u] = (rk[u] < rk[rt] && a[rt] - a[u] == de[u] + k);
    son[u] = 0;
    for (int v : g[u]) if (v != fa) 
    {
        dfs(v, u); mxd[u] = max(mxd[u], mxd[v]);
        if (mxd[v] > mxd[son[u]]) son[u] = v;
    }
}
void Dfs(int u, int fa, int tp)
{
    if (son[u]) Dfs(son[u], u, tp), add(s[u], s[son[u]]);
    int f0 = s[son[u]], f1 = f[tp][min(2001,de[u]-(k/2))], f2 = 0;
    for (int v : g[u]) if (v != fa && v != son[u]) 
    {
        Dfs(v, u, v); add(s[u], s[v]);
        int w0 = s[v], w1 = f[v][min(2001,de[u]-(k/2))];
        f2 = ad(ad(ml(f2, ad(w1, 1)), ml(f1, w0)), ml(f0, w1)); 
        add(f0, w0); add(f1, ml(ad(f1, 1), w1));
        for (int i = de[v]; i <= mxd[v]; i++) f[tp][i] += f[v][i], f[v][i] = 0;
    }
    add(ans, ad(f1, f2));
    f[tp][de[u]] += ok[u]; add(s[u], ad(f1, f2));
}   
void DFS(int u, int fa)
{
    h[u] = 0;
    for (int v : g[u]) if (v != fa) DFS(v, u), add(h[u], h[v]);
    if (ok[u]) add(h[u], ad(h[u], 1));
}
int main()
{
    // FILE("");
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> T; de[0] = -1;
    while (T--)
    {
        for (int i = 1; i <= n; i++) g[i].clear();
        cin >> n >> k; ans = 0;
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, g[u].pb(v), g[v].pb(u);
        for (int i = 1; i <= n; i++) cin >> a[i], id[i] = i;
        sort(id + 1, id + n + 1, [&](int x, int y){return a[x] < a[y];});
        for (int i = 1; i <= n; i++) rk[id[i]] = i;
        for (int i = 1; i <= n; i++)
        {
            rt = i; dfs(i, 0); int tmp = ans;
            if (k > 0 || (abs(k) & 1))
            {
                add(ans, 1);
                for (int j = 1; j <= n; j++) add(ans, ok[j]);
            }
            else if (k < 0)
            {
                Dfs(i, 0, i); add(ans, 1);
                memset(f[i], 0, sizeof(f[i])); memset(s, 0, sizeof(s));
            }
            else DFS(i, 0), add(ans, ad(h[i], 1));
            // cerr << rk[i] << " " << ans << "\n";
            cerr << ans - tmp << "\n";
        }
        cout << ans << "\n";
    }
    return 0;
}
//1 1 2 4 8 2 1 1 4