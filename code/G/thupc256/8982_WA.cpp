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

signed main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m; dsu::init();
    vector<array<int, 3>> all;
    int sum = 0;
    for (int i = 1, u, v, w; i <= m; i++) cin >> u >> v >> w, sum += w, all.push_back({u, v, w});
    int s, l; cin >> s >> l;
    for (int i = 1, x, lst = -1; i <= l; i++)
    {
        cin >> x, mk[x] = true;
        if (lst != -1) dsu::unite(lst, x);
        lst = x;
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
