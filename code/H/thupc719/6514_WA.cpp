#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

constexpr int N = 2000010;
int n, a[N];
vector<int>e[N];
ll f[N], g[N], ans;

void dfs(int u, int fa)
{
    for (int v : e[u]) if (v != fa) dfs(v, u);
    if (a[u] > 0) f[u] = a[u];
    else g[u] = -a[u];

    ll tf[3] = {0, 0, 0}, tg[3] = {0, 0, 0};
    for (int v : e[u]) if (v != fa)
    {
        for (int i = 0; i <= 2; i ++)
        {
            if (f[v] > tf[i])
            {
                for (int j = 2; j >= i + 1; j --)tf[j] = tf[j - 1];
                tf[i] = f[v];
                break;
            }
        }
        for (int i = 0; i <= 2; i ++)
        {
            if (g[v] > tg[i])
            {
                for (int j = 2; j >= i + 1; j --) tg[j] = tg[j - 1];
                tg[i] = g[v];
                break;
            }
        }
    }
    ll val = max(tf[1] - f[u], tg[1] - g[u]); val = max(val, min(tf[0] - f[u], tg[0] - g[u]));
    val = max(val, 0ll);
    f[u] += val, g[u] += val;
    
    ans += f[u] + g[u];
    for (int v : e[u]) if (v != fa)
    {
        ans -= min(f[u], f[v]);
        ans -= min(g[u], g[v]);
    }
}

void sol()
{
    cin >> n;
    for (int i = 1; i <= n; i ++) cin >> a[i];
    for (int i = 1; i < n; i ++)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    cout << ans << '\n';
    // for (int i = 1; i <= n; i ++) cout << f[i] << ' '; cout << endl;
    // for (int i = 1; i <= n; i ++) cout << g[i] << ' '; cout << endl;
    for (int i = 1; i <= n; i ++)e[i].clear(), ans = 0, f[i] = g[i] = 0;
}

int main()
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int T = 1;
    cin >> T;
    while (T --) sol();

    return 0;
}
/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5

*/