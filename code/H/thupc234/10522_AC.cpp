#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;
using i64 = long long;
using vi64 = vector<i64>;
using pii64 = pair<i64, i64>;
using pii = array<int, 2>;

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
    vector<array<i64, 2>> dp(n);
    vector<array<i64, 2>> mx(n);
    i64 ans = 0;
    auto dfs2 = [&] (auto& dfs2, int u, int p) -> void
    {
        if (u && G[u].size() == 1)
        {
            if (A[u] <= 0)
            {
                dp[u][0] = -A[u];
            }
            else
            {
                dp[u][1] = A[u];
            }
            return;
        }
        for (auto v : G[u])
        {
            if (v == p)
            {
                continue;
            }
            dfs2(dfs2, v, u);
            auto [a, b] = dp[v];
            if (D[v] >= 0)
            {
                a += D[v];
            }
            else
            {
                b -= D[v];
            }
            // cerr << v << ' ' << a << ' ' << b << '\n';
            ans = max({ans, b + mx[u][0], a + mx[u][1]});
            mx[u][0] = max(a, mx[u][0]);
            mx[u][1] = max(b, mx[u][1]);
        }
        // cerr << u << ' ' << dp[u][0] << ' ' << dp[u][1] << '\n';
        dp[u] = mx[u];
    };
    dfs2(dfs2, 0, 0);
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