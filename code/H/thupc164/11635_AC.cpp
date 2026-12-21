
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

#define MAXN 2000006

using ll = long long;

int n;

ll a[MAXN];

vector<int> e[MAXN];

ll f[MAXN][2], g[MAXN];

void dfs(int p, int fa)
{
    vector<ll> st;
    if (a[p] > 0)
    {
        st.push_back(0);
        st.push_back(0);
    }
    else
    {
        st.push_back(-a[p]);
        st.push_back(-a[p]);
    }
    ll sw = 0;
    for (int u : e[p])
    {
        if (u == fa)
        {
            continue;
        }
        dfs(u, p);
        if (a[u] < a[p]) // break points at i, i+a[p]-a[u]
        {
            // f[u][0], f[u][1], i, i + a[p] - a[u]
            // 1. i + a[p] - a[u] <= f[u][1]
            ll p1 = f[u][0] - a[p] + a[u];
            /**
             * min point at j = i + a[p] - a[u]
             * val = g[u] - min(i, j) - min(i + a[p], j + a[u])
             *     = g[u] - 2i - a[p] + a[u]
             */
            // 2. i <= f[u][0] < i + a[p] - a[u]
            /**
             * min point at j = f[u][0]
             * val = g[u] - min(i, j) - min(i + a[p] - a[u], j) + a[u]
             *     = g[u] - f[u][0] - i - a[u]
             */
            // 3. f[u][0] < i <= f[u][1]
            ll p3 = f[u][1];
            /**
             * min point at j = i
             * val = g[u] + i - f[u][0] - i - (i + a[u])
             *     = g[u] - f[u][0] - i - a[u]
             */
            // 4. f[u][1] < i
            /**
             * min point at j = f[u][1]
             * val = g[u] + f[u][1] - f[u][0] - min(i, j) - min(i + a[p], j + a[u])
             *     = g[u] + f[u][1] - f[u][0] - 2j - a[u]
             */
            // (-inf, p1]: g[u] - a[p] + a[u] - 2i
            // (p1, p3]: g[u] - f[u][0] - a[u] - i
            // (p3, inf): g[u] - f[u][0] - f[u][1] - a[u]
            st.push_back(p3);
            st.push_back(p1);
            sw += g[u] - f[u][0] - f[u][1] - a[u];
        }
        else
        {
            // f[u][0], f[u][1], i - a[u] + a[p], i
            ll p1 = f[u][0], p3 = f[u][1] - a[p] + a[u];
            // f[u][1] < i - a[u] + a[p]
            /**
             * j = f[u][1]
             * val = g[u] + f[u][1] - f[u][0] - j - min(i - a[u] + a[p], j) - a[u]
             *     = g[u] + f[u][1] - f[u][0] - 2j + a[u]
             *     = g[u] - f[u][1] - f[u][0] + a[u]
             */
            st.push_back(p1);
            st.push_back(p3);
            sw += g[u] - f[u][0] - f[u][1] - a[u];
        }
    }
    partial_sort(st.begin(), st.begin() + 2, st.end(), greater<ll>());
    ll u = st[1], v = st[0];
    f[p][0] = u, f[p][1] = v;
    g[p] = sw + (v - u) + 2 * u + a[p];
    // clog << g[p] << ' ' << f[p][0] << ' ' << f[p][1] << ' ' << sw << endl;
}

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        e[i].clear();
        cin >> a[i];
    }
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 1);
    cout << g[1] << '\n';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
