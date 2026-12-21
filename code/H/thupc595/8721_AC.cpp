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
        int mx1 = 0, mx2 = 0;
        for (auto v : edge[u])
        {
            if (v == f)
                continue;
            dfs(dfs, v, u);
            auto [al, ar] = p[v];
            int dl = al + a[v], dr = ar + a[v];
            int b1 = min(al, dl - a[u]);
            int b2 = max(ar, dr - a[u]);
            if (b1 > mx1)
                mx2 = mx1, mx1 = b1;
            else if (b1 > mx2)
                mx2 = b1;
            if (b2 > mx1)
                mx2 = mx1, mx1 = b2;
            else if (b2 > mx2)
                mx2 = b2;
        }
        int x = max(0ll, -a[u]);
        p[u] = {max(x, mx2), max(x, mx1)};
    };
    dfs(dfs, 1, 0);
    auto [add, del] = p[1];
    ans += add + del + a[1];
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