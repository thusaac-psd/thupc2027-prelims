#include <algorithm>
#include <iostream>
#include <vector>

#define int long long

using std::cin;
using std::cout;
using std::max;
using std::min;
using std::vector;

const int N = 2e6;

int a[N + 10], L[N + 10], R[N + 10];
vector<int> g[N + 10];

void update(int u, int x) { (x > R[u]) ? (L[u] = R[u], R[u] = x, 0) : ((x > L[u]) && (L[u] = x, 0)); }

void dfs(int u, int fa)
{
    L[u] = R[u] = max(a[u], 0ll);
    for (int v : g[u])
    {
        if (v == fa) continue;
        dfs(v, u);
        int d = a[v] - a[u];
        update(u, L[v] - max(d, 0ll));
        update(u, R[v] - min(d, 0ll));
    }
}

void solve()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i], g[i].clear();
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
    dfs(1, 0);
    cout << L[1] + R[1] - a[1] << '\n';
}

signed main()
{
    std::ios::sync_with_stdio(false), cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
