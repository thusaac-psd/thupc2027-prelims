#include <bits/stdc++.h>

using namespace std;

#define int long long

const int N = 3e5 + 10;

int n, m;
bool mk[N];

namespace dsu
{
    int fa[N];

    void init()
    {
        for (int i = 1; i <= n; i++) fa[i] = i;
    }

    int find(int x)
    {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }

    void unite(int x, int y)
    {
        x = find(x), y = find(y);
        fa[x] = y;
    }
}

bool A[N], B[N];
vector<int> adj[N], radj[N];

signed main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m; dsu::init();
    vector<array<int, 3>> all;
    int sum = 0;
    for (int i = 1, u, v, w; i <= m; i++) cin >> u >> v >> w, adj[u].push_back(v), radj[v].push_back(u), sum += w, all.push_back({u, v, w});
    int s, l; cin >> s >> l;
    for (int i = 1, x, lst = -1; i <= l; i++)
    {
        cin >> x, mk[x] = true;
        if (lst != -1) dsu::unite(lst, x);
        lst = x;
    }
    queue<int> q; q.push(s), A[s] = true;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int x : adj[u])
            if (!A[x]) A[x] = true, q.push(x);
    }
    for (int i = 1; i <= n; i++)
        if (mk[i]) q.push(i), B[i] = true;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int v : radj[u])
            if (!B[v]) B[v] = true, q.push(v);
    }

    // for (int i = 1; i <= n; i++) cout << A[i]; cout << endl;
    // for (int i = 1; i <= n; i++) cout << B[i]; cout << endl;
    for (int i = 1; i <= n; i++) A[i] &= B[i];

    for (int i = 0; i < m; i++)
    {
        auto &[u, v, w] = all[i];
        if (!A[u] || !A[v]) sum -= w, w = 0;//, cout << "***" << w << endl, w = 0;
    }

    sort(all.begin(), all.end(), [](auto a, auto b) { return a[2] > b[2]; });
    int ans = 0;
    for (auto [u, v, w] : all)
    {
        if (dsu::find(u) != dsu::find(v))
        {
            ans += w;
            dsu::unite(u, v);
        }
    }
    cout << sum - ans << '\n';
}
