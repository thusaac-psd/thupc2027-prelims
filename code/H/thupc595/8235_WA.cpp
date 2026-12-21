#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using l64 = long double;
#define int i64
typedef pair<int, int> PII;
const int inf = 1e9;
// 切勿焦躁
void solve()
{
    int n, ans = 0;
    cin >> n;
    vector<int> a(n + 1);
    vector<PII> p(n + 1);
    vector<vector<int>> edge(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
    }
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    auto dfs = [&](auto &&dfs, int u, int f) -> void
    {
        int d1 = 0, d2 = 0, a1 = 0, a2 = 0;
        for (auto v : edge[u])
        {
            if (v == f)
                continue;
            dfs(dfs, v, u);
            auto [add, del] = p[v];
            if (del > d1)
                d2 = d1, d1 = del;
            else if (del > d2)
                d2 = del;
            if (add > a1)
                a2 = a1, a1 = add;
            else if (add > a2)
                a2 = add;
        }
        int c = a[u] + a2 - d2;
        if (c > 0)
        {
            d2 += c;
        }
        else
        {
            a2 -= c;
        }
        for (auto v : edge[u])
        {
            if (v == f)
                continue;
            auto [add, del] = p[v];
            ans += max(0ll, add - a2);
            ans += max(0ll, del - d2);
        }
        p[u] = {a2, d2};
    };
    dfs(dfs, 1, 0);
    auto [add, del] = p[1];
    ans += add + del;
    cout << ans << endl;
}
//=====================================
signed main()
{
#ifdef LOCAL
    bool _be;
    freopen("in.in", "r", stdin);
    freopen("out.out", "w", stdout);
    clock_t __c1 = clock();
#endif
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    //=====================================
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
//=====================================
#ifdef LOCAL
    bool _ed;
    cerr << fabs(&_ed - &_be) / 1048576.0 << "MB" << endl;
    cerr << "Time used: " << clock() - __c1 << " ms" << endl;
#endif
    return 0;
}