#include <bits/stdc++.h>
using namespace std;
template <typename T> void chkmx(T &x, T y) { x = max(x, y); }
template <typename T> void chkmn(T &x, T y) { x = min(x, y); }
using ll = long long;
const ll inf = 1e18;
void solve()
{
    int n;
    cin >> n;
    vector<ll> val(n + 1);
    vector<vector<int>> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        a[u].emplace_back(v);
        a[v].emplace_back(u);
    }
    ll ans = -inf;
    auto dfs = [&](auto self, int u = 1, int p = 0, ll tmp = -inf) -> ll
    {
        // cerr << u << ' ' << p << '\n';
        chkmx(tmp, abs(val[u]));
        // cerr << u << ' ' << tmp << ' ' << abs(val[u]) << '\n';
        chkmx(ans, tmp + abs(val[u]));
        ll f = abs(val[u]);
        ll g = -inf;
        for (int v : a[u])
        {
            if (v == p)
                continue;
            ll t = self(self, v, u, tmp + abs(val[u] - val[v])) + abs(val[u] - val[v]);
            if (t > f)
                g = f, f = t;
            else if (t > g)
                g = t;
        }
        chkmx(ans, f + g);
        return f;
    };
    dfs(dfs);
    cout << (ans >> 1) << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}