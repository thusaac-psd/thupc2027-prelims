#include <bits/stdc++.h>
#define ll long long
#define int long long
using namespace std;
const int N = 2e6 + 5;
int T, n, a[N];
ll ans = 0;
struct edge
{
    int nxxt, to;
} e[N << 1];
int head[N], tot;
int deg[N];
void add(int a, int b)
{
    deg[a]++;
    e[++tot] = (edge){head[a], b};
    head[a] = tot;
}
ll f[N], g[N];
int dfs(int u, int fa)
{
    if (fa != 0 && deg[u] == 1)
        return a[u];
    int maxn = 0, minn = 0, r0 = 0, d0 = 0;
    ll sum1 = 0, sum2 = 0;
    int F = 0, G = 0;
    for (int i = head[u]; i; i = e[i].nxxt)
    {
        const int v = e[i].to;
        if (v == fa)
            continue;
        int ret = dfs(v, u);
        F += f[v];
        G += g[v];
        if (ret > 0)
            r0++, sum1 += ret;
        if (ret < 0)
            d0++, sum2 += ret;
        maxn = max(maxn, ret);
        minn = min(minn, ret);
    }
    int t = a[u];
    // maxn = max(maxn, t);
    // minn = min(minn, t);
    if (a[u] > 0)
        r0++;
    if (a[u] < 0)
        d0++;
    if (sum1 - maxn >= maxn || a[u] >= maxn)
    {
        t -= maxn;
        ans += maxn;
        f[u] += maxn;
    }
    else
    {
        t -= sum1 - maxn;
        ans += sum1 - maxn;
        f[u] += sum1 - maxn;
        ans += maxn - (sum1 - maxn);
    }
    if (sum2 - minn <= minn || a[u] <= minn)
    {
        t -= minn;
        ans -= minn;
        g[u] += minn;
    }
    else
    {
        t -= sum2 - minn;
        ans -= sum2 - minn;
        g[u] += sum2 - minn;
        ans -= minn - (sum2 - minn);
    }
    if (t > 0)
        t = max(0ll, t - F);
    if (t < 0)
        t = min(0ll, t - G);
    // ans += abs(t);
    // cerr << t << " " << ans << endl;
    return t;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while (T--)
    {
        cin >> n;
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        for (int i = 1; i < n; i++)
        {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        int ret = dfs(1, 0);
        ans += abs(ret);
        cout << ans << endl;
        ans = 0;
        fill(head + 1, head + n + 1, 0);
        fill(f + 1, f + n + 1, 0);
        fill(g + 1, g + n + 1, 0);
        tot = 0;
    }
}