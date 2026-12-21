#include <bits/stdc++.h>
template <typename T>
bool read(T &x)
{
    int f = 1;
    char ch = getchar();
    while (!isdigit(ch))
    {
        if (ch == EOF)
            return 0;
        if (ch == '-')
            f = -1;
        ch = getchar();
    }
    x = 0;
    while (isdigit(ch))
    {
        x = (x << 1) + (x << 3) + (ch ^ '0');
        ch = getchar();
    }
    x *= f;
    return 1;
}
template <typename T, typename... t>
bool read(T &x, t &...oth)
{
    return read(x) && read(oth...);
}
template <typename T>
void put(T x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x >= 10)
        put(x / 10);
    putchar((x % 10) ^ '0');
}
template <typename T, typename... t>
void put(T x, t... oth)
{
    put(x);
    put(oth...);
}
template <typename T>
void write(T x)
{
    put(x);
    putchar('\n');
}
template <typename T, typename... t>
void write(T x, t... oth)
{
    put(x);
    putchar(' ');
    write(oth...);
}
#define int long long
using namespace std;
#define ll long long
#define INF 214748364719260817ll
#define MAXN 2147483647ll
using namespace std;
constexpr int mod=1e9+7;
ll n, k;
ll head[4010], cnt;
struct ed
{
    ll v, next;
} edge[300000];
void add(ll u, ll v)
{
    edge[++cnt].v = v;
    edge[cnt].next = head[u];
    head[u] = cnt;
    edge[++cnt].v = u;
    edge[cnt].next = head[v];
    head[v] = cnt;
}
ll f[300000][21], tot, lg[300000], dfn[4010], dep[4010];
ll from[300000][21];
void dfs(ll id, ll fa)
{
    // cout<<id<<"??\n";
    dep[id] = dep[fa] + 1;
    f[dfn[id] = ++tot][0] = f[dfn[fa]][0] + 1;
    from[dfn[id]][0] = id;
    for (ll i = head[id]; i; i = edge[i].next)
    {
        ll v = edge[i].v;
        if (v == fa)
            continue;
        dfs(v, id);
        f[++tot][0] = dep[id];
        from[tot][0] = id;
    }
}
ll get_lca(ll u, ll v)
{
    if (dfn[u] > dfn[v])
        swap(u, v);
    ll use = lg[dfn[v] - dfn[u] + 1];
    ll r1 = from[dfn[u]][use], r2 = from[dfn[v] - (1 << use) + 1][use];
    return dep[r1] < dep[r2] ? r1 : r2;
}
int a[4010];
ll res, du[4010];
vector<ll> ed[4010];
struct px
{
    ll u, v;
} g[300000];
bool vis[4010];
void solve()
{
    for (int i = 0; i < 4010; i++)
    {
        ed[i].clear();
        vis[i] = 0;
        du[i] = 0;
        dep[i] = 0;
        head[i] = 0;
        edge[i] = {0, 0};
        dfn[i] = 0;
        g[i] = {0, 0};
    }
    read(n, k);
    ll u, v;
    for (ll i = 1; i < n; ++i)
        read(u, v), add(u, v);
    for (int i = 1; i <= n; i++)
        read(a[i]);
    for (ll i = 2; i <= 2 * n - 1; ++i)
        lg[i] = lg[i >> 1] + 1;
    dfs(1, 0);
    for (ll i = tot; i > 0; --i)
        for (ll j = 1; (i + (1 << j) - 1) <= tot; ++j)
        {
            f[i][j] = f[i][j - 1];
            from[i][j] = from[i][j - 1];
            if (f[i][j] > f[i + (1 << (j - 1))][j - 1])
                f[i][j] = f[i + (1 << (j - 1))][j - 1], from[i][j] = from[i + (1 << (j - 1))][j - 1];
        }
    int m = 0;
    res = n;
    for (int i = 1; i <= n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            if (dep[i] + dep[j] - dep[get_lca(i, j)] * 2 + k == abs(a[i] - a[j]))
            {
                res++;
                res%=mod;
                g[++m] = {i, j};
            }
        }
    }
    for (ll i = 1; i <= m; ++i)
        ++du[g[i].u], ++du[g[i].v];
    for (ll i = 1; i <= m; ++i)
        if (du[g[i].u] > du[g[i].v] || (du[g[i].u] == du[g[i].v] && g[i].u < g[i].v))
            ed[g[i].u].push_back(g[i].v);
        else
            ed[g[i].v].push_back(g[i].u);
    for (ll i = 1; i <= n; ++i)
    {
        for (auto j : ed[i])
            vis[j] = 1;
        for (auto j : ed[i])
            for (auto k : ed[j])
                if (vis[k])
                    ++res,res%=mod;
        for (auto j : ed[i])
            vis[j] = 0;
    }
    write(res);
    for (ll i = tot; i > 0; --i)
        for (ll j = 1; (i + (1 << j) - 1) <= tot; ++j)
            f[i][j] = from[i][j] = 0;
    for (int i = 1; i <= m; i++)
        g[i] = {0, 0};
}
signed main()
{
    int t;
    read(t);
    while (t--)
    {
        solve();
    }
}