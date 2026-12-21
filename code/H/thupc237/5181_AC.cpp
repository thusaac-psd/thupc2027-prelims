# include <bits/stdc++.h>
# define int long long
using namespace std;
const int N = 2e6 + 10;
int n;
int a[N];
vector < int > g[N];
pair < int, int > top[N];
void add(int u, int x)
{
    if (x <= 0) return ;
    if (x >= top[u].first)
    {
        top[u].second = top[u].first;
        top[u].first = x;
    }
    else if (x > top[u].second)
    {
        top[u].second = x;
    }
}
void dfs(int u, int fa)
{
    top[u] = {0, 0};
    for (int v : g[u])
    {
        if (v == fa) continue;
        dfs(v, u);
        int d1 = max(0ll, a[v]) - max(0ll, a[u]);
        int d2 = max(0ll, -a[v]) - max(0ll, -a[u]);
        int maxx = max(d1, d2);
        if (d1 < d2) swap(d1, d2);
        if (top[v].first > 0)
        {
            add(u, top[v].first + d1);
            if (top[v].second > 0) add(u, top[v].second + d2);
        }
        else
        {
            add(u, d1);
            add(u, d2);
        }
    }
}
void solve()
{
    for (int i = 1; i <= n; i ++) g[i].clear();
    cin >> n;
    for (int i = 1; i <= n; i ++) cin >> a[i];
    for (int i = 1, u, v; i < n; i ++)
    {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cout << llabs(a[1]) + top[1].first + top[1].second << '\n';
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