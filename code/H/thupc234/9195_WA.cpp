#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;
using i64 = long long;
using vi64 = vector<i64>;

void CuteCube()
{
    int n;
    cin >> n;
    vi A(n);
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }
    vector<vi> G(n);
    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if (n == 1)
    {
        cout << abs(A[0]) << '\n';
        return;
    }
    if (A[0] < 0)
    {
        for (int i = 0; i < n; i++)
        {
            A[i] = -A[i];
        }
    }
    vi64 D(n), pa(n);
    auto dfs1 = [&] (auto& dfs1, int u, int p, i64 fa) -> void
    {
        D[u] = A[u] - fa;
        pa[u] = p;
        for (auto v : G[u])
        {
            if (v == p)
            {
                continue;
            }
            dfs1(dfs1, v, u, A[u]);
        }
    };
    dfs1(dfs1, 0, 0, 0);
    vi64 dp(n);
    vector<pair<i64, i64>> mx{};
    auto dfs2 = [&] (auto& dfs2, int u, int p, i64 dp) -> void
    {
        if (D[u] > 0)
        {
            dp += D[u];
        }
        if (u && G[u].size() == 1)
        {
            if (A[u] < 0)
            {
                dp -= A[u];
            }
            mx.emplace_back(dp, u);
            sort(mx.begin(), mx.end(), greater());
            if (mx.size() >= 3)
            {
                mx.pop_back();
            }
            return;
        }
        for (auto v : G[u])
        {
            if (v == p)
            {
                continue;
            }
            dfs2(dfs2, v, u, dp);
        }
    };
    dfs2(dfs2, 0, 0, 0);
    if (mx.size() == 1)
    {
        cout << mx[0].first << '\n';
        return;
    }
    i64 ans = 0;
    int p = mx[0].second;
    vi sp(n);
    while (1)
    {
        sp[p] = 1;
        if (p == 0)
        {
            break;
        }
        p = pa[p];
    }
    p = mx[1].second;
    while (1)
    {
        sp[p] = 1;
        if (p == 0)
        {
            break;
        }
        p = pa[p];
    }
    for (int i = 0; i < n; i++)
    {
        if (sp[i] && D[i] > 0)
        {
            ans += D[i];
        }
    }
    if (A[mx[0].second] < 0)
    {
        ans -= A[mx[0].second];
    }
    if (A[mx[1].second] < 0)
    {
        ans -= A[mx[1].second];
    }
    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--)
    {
        CuteCube();
    }
}