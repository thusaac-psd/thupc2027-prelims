#include <bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 3e6 + 9;

int n;
int a[N];
vector<int> e[N];

int g;

void dfs(int u, int fa)
{
    if (abs(a[u]) > abs(a[g]))
    {
        g = u;
    }

    for (int v : e[u])
    {
        if (v == fa)
        {
            continue;
        }

        dfs(v, u);
    }
}

int dfs2(int u, int fa)
{
    int val = 0;
    for (int v : e[u])
    {
        if (v == fa)
        {
            continue;
        }

        val = max(val, dfs2(v, u));
    }

    if (a[g] > 0)
    {
        if (a[u] > 0)
        {
            val = max(val, a[u]);
        }
        
        a[u] -= val;
    }
    else
    {
        if (a[u] < 0)
        {
            val = max(val, -a[u]);
        }

        a[u] += val;
    }

    return val;
}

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

void work()
{
    scanf("%d", &n);

    for (int i = 1; i <= n; ++i)
    {
        e[i].clear();
    }

    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", a + i);
    }

    for (int i = 1; i < n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }

    ll ans = 0;
    while (1)
    {
        g = 0;
        dfs(1, 0);

        if (a[g] == 0)
        {
            break;
        }

        ans += dfs2(g, 0);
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