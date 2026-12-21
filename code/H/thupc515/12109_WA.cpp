#include <bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 3e6 + 9;

int n;
int a[N];
vector<int> e[N];

ll f[N], g[N], val[N];

// int g;

// void dfs(int u, int fa)
// {
//     if (abs(a[u]) > abs(a[g]))
//     {
//         g = u;
//     }

//     for (int v : e[u])
//     {
//         if (v == fa)
//         {
//             continue;
//         }

//         dfs(v, u);
//     }
// }

// int dfs2(int u, int fa)
// {
//     int val = 0;
//     for (int v : e[u])
//     {
//         if (v == fa)
//         {
//             continue;
//         }

//         val = max(val, dfs2(v, u));
//     }

//     if (a[g] > 0)
//     {
//         if (a[u] > 0)
//         {
//             val = max(val, a[u]);
//         }
        
//         a[u] -= val;
//     }
//     else
//     {
//         if (a[u] < 0)
//         {
//             val = max(val, -a[u]);
//         }

//         a[u] += val;
//     }

//     return val;
// }

/*

7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4


*/

bool vis[N];

void work()
{
    scanf("%d", &n);

    for (int i = 1; i <= n; ++i)
    {
        e[i].clear();
        vis[i] = 0;
    }

    ll ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", a + i);
        ans += abs(a[i]);

        if (a[i] >= 0)
        {
            f[i] = a[i];
            g[i] = 0;
        }
        else
        {
            f[i] = 0;
            g[i] = -a[i];
        }
    }

    for (int i = 1; i < n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }

    queue<int> q;

    for (int i = 1; i <= n; ++i)
    {
        val[i] = 0;
        for (int j : e[i])
        {
            if (f[j] > f[i])
            {
                ++val[i];
            }
            if (g[j] > g[i])
            {
                ++val[i];
            }
        }

        if (val[i] >= 2)
        {
            q.push(i);
            vis[i] = 1;
        }
    }

    int tim = 0;

    while (!q.empty())
    {
        ll lst = ans;

        int u = q.front();
        q.pop();

        vis[u] = 0;

        ll maxn = 0, maxm = 0, maxp = 0;

        for (int v : e[u])
        {
            if (f[v] > f[u])
            {
                ll tmp = f[v] - f[u];
                if (tmp > maxn)
                {
                    maxp = maxm;
                    maxm = maxn;
                    maxn = tmp;
                }
                else if (tmp > maxm)
                {
                    maxp = maxm;
                    maxm = tmp;
                }
                else if (tmp > maxp)
                {
                    maxp = tmp;
                }
            }
            if (g[v] > g[u])
            {
                ll tmp = g[v] - g[u];
                if (tmp > maxn)
                {
                    maxp = maxm;
                    maxm = maxn;
                    maxn = tmp;
                }
                else if (tmp > maxm)
                {
                    maxp = maxm;
                    maxm = tmp;
                }
                else if (tmp > maxp)
                {
                    maxp = tmp;
                }
            }
        }

        val[u] = 0;

        for (int v : e[u])
        {
            if (f[u] <= f[v] && f[u] + maxm > f[v])
            {
                ++val[v];
            }
            if (g[u] <= g[v] && g[u] + maxm > g[v])
            {
                ++val[v];
            }

            ans -= min(maxm, max(0ll, f[v] - f[u]));
            ans -= min(maxm, max(0ll, g[v] - g[u]));

            if (val[v] >= 2 && !vis[v])
            {
                q.push(v);
                vis[v] = 1;
            }

            if (f[v] > f[u] + maxm)
            {
                ++val[u];
            }
            if (g[v] > g[u] + maxm)
            {
                ++val[u];
            }
        }

        ans += maxm + maxm;
        f[u] += maxm;
        g[u] += maxm;

        if (val[u] >= 2)
        {
            q.push(u);
            vis[u] = 1;
        }

        if (lst == ans)
        {
            ++tim;
            if (tim > n)
            {
                break;
            }
        }
        else
        {
            tim = 0;
        }
    }

    printf("%lld\n", ans);
}

int _;

int main()
{
    scanf("%d", &_);
    // _ = 1;

    while (_--)
    {
        work();
    }

    return 0;
}