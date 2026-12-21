#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout)
#define int long long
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
const int N = 1e6 + 5;
int n, m, c, k, s, U[N], V[N], W[N], p[N]; bool o[N], o2[N];
vector <int> g[N], G[N]; ll sum;
queue <int> q;
int fa[N]; bool f[N];
int find(int u) {return fa[u] == u ? u : fa[u] = find(fa[u]);}
bool mrg(int u, int v)
{
    u = find(u); v = find(v);
    if (!f[u] && !f[v]) return 0;
    if (u == v) return f[u] = 0, 1;
    f[u] &= f[v]; fa[v] = u; return 1;
}
signed main()
{
    // FILE("");
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) fa[i] = i, f[i] = 1;
    for (int i = 1; i <= m; i++) cin >> U[i] >> V[i] >> W[i], g[V[i]].pb(U[i]), G[U[i]].pb(V[i]);
    cin >> s >> k; o2[s] = 1; q.push(s);
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int v : G[u]) if (!o2[v]) o2[v] = 1, q.push(v);
    }
    for (int i = 1, x; i <= k; i++) cin >> x, q.push(x), o[x] = 1, f[x] = 0;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (!o[v]) o[v] = 1, q.push(v);
    }
    for (int i = 1; i <= m; i++) if (o2[U[i]] && o[V[i]]) p[++c] = i, sum += W[i];
    sort(p + 1, p + c + 1, [&](int x, int y){return W[x] > W[y];});
    for (int i = 1; i <= m; i++)
    {
        int u = U[p[i]], v = V[p[i]], w = W[p[i]];
        if (mrg(u, v)) sum -= w;
    }
    cout << sum << "\n";
    return 0;
}