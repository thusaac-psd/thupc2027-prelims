# include <bits/stdc++.h>
# define int long long
using namespace std;
const int N = 3e5 + 10;
const int mod = 1e9 + 7;
int n, k;
vector < int > g[N];
int a[N];
int pow2[N];
int inv[N];
int ans;
int dis[N];
int res = 0;
int father[N];
int dep[N];
int path[N];
int cnt[N];
int s[N], t[N];
vector < int > vec;
void dfs(int u, int fa)
{
    dis[u] = dis[fa] + 1;
    for (int v : g[u])
    {
        if (v == fa) continue;
        dfs(v, u);
    }
}
void dfs(int i, int u, int fa, int d, int p)
{
    if (u != i && a[u] == a[i] + d)
    {
        p ++;
        res = (res + pow2[p - 1]) % mod;
    }
    for (int v : g[u])
    {
        if (v == fa) continue;
        dfs(i, v, u, d + 1, p);
    }
}
void dfs(int i, int u, int fa, int d)
{
    father[u] = fa;
    dep[u] = d;
    vec.push_back(u);
    path[d] = u;
    if (i != u)
    {
        if (d >= -k)
        {
            if (a[u] == a[i] + d + k)
            {
                bool ok = 1;
                if (d == -k)
                {
                    if (u < i) ok = 0;
                }
                if (ok)
                {
                    cnt[path[d + (k / 2) + 1]] ++;
                }
            }
        }
    }
    for (int v : g[u])
    {
        if (v == fa) continue;
        dfs(i, v, u, d + 1);
    }
}
void init()
{
    pow2[0] = 1;
    for (int i = 1; i <= n + 2; i ++)
    {
        pow2[i] = pow2[i - 1] * 2ll % mod;
    }
    inv[1] = 1;
    for (int i = 2; i <= n + 2; i ++)
    {
        inv[i] = (mod - (mod / i) * inv[mod % i] % mod) % mod;
    }   
}
void solve()
{
    cin >> n >> k;
    for (int i = 1; i <= n; i ++)
    {
        g[i].clear();
        s[i] = 0;
    }
    ans = 0;
    init();
    for (int i = 1, u, v; i < n; i ++)
    {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i ++) cin >> a[i];
    ans = n;
    dis[0] = -1;
    if (k > 0)
    {
        for (int i = 1; i <= n; i ++)
        {
            dfs(i, 0);
            for (int j = i + 1; j <= n; j ++)
            {
                if (llabs(a[i] - a[j]) == dis[j] + k)
                {
                    ans ++;
                    if (ans >= mod) ans -= mod;
                }
            }
        }
    }
    if (!k)
    {
        for (int i = 1; i <= n; i ++)
        {
            res = 0;
            dfs(i, i, 0, 0, 0);
            ans = (ans + res) % mod;
        }
    }
    if (k < 0)
    {
        if (k % 2)
        {
            for (int i = 1; i <= n; i ++)
            {
                dfs(i, 0);
                for (int j = i + 1; j <= n; j ++)
                {
                    if (llabs(a[i] - a[j]) == dis[j] + k)
                    {
                        ans ++;
                        if (ans >= mod) ans -= mod;
                    }
                }
            }
        }
        else
        {
            if (-k > n - 1) return cout << n << '\n', void();
            for (int i = 1; i <= n; i ++)
            {
                vec.clear();
                for (int i = 1; i <= n; i ++) cnt[i] = 0;
                dfs(i, i, 0, 0);
                for (int _ = vec.size() - 1; _ >= 0; _ --)
                {
                    int u = vec[_];
                    int p = 1, sum = 0;
                    for (int v : g[u])
                    {
                        if (father[v] == u)
                        {
                            p = p * (1ll + cnt[v]) % mod;
                            sum = (sum + s[v]) % mod;
                        }
                    }
                    int tmp = (p - 1 + mod) % mod;
                    for (int v : g[u])
                    {
                        if (father[v] == u)
                        {
                            tmp = (tmp + (p * inv[1 + cnt[v]] % mod - 1 + mod) % mod * s[v] % mod) % mod;
                        }
                    }
                    t[u] = tmp;
                    s[u] = (tmp + sum) % mod;
                }
                ans = (ans + s[i]) % mod;
            }
        }
    }
    cout << ans << '\n';
}
signed main()
{
    ios :: sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T --) solve();
    return 0;
}