#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int MAXN = 2e6 + 10;
constexpr ll INFLL = 0x3f3f3f3f3f3f3f3f;
int n, a[MAXN];
vector<ll> pos[MAXN];
vector<int> g[MAXN];
void update(int u, int delta1, int delta2) { 
    if (delta1 > delta2) swap(delta1, delta2);
    while (pos[u].size() > 2) pos[u].pop_back();
    while (pos[u].size() < 2) pos[u].emplace_back(0);
    assert(delta2 >= 0);
    pos[u][1] = max(pos[u][1] + delta1, 0ll);
    pos[u][0] += delta2;
}
void dfs(int u, int pre) {
    pos[u].clear();
    for (auto v : g[u]) {
        if (v == pre) continue;
        dfs(v, u);
        update(v, max(a[v], 0) - max(a[u], 0), max(-a[v], 0) - max(-a[u], 0));
        for (auto w : pos[v]) pos[u].emplace_back(w);
    }
    sort(pos[u].begin(), pos[u].end(), greater<ll>{});
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cas;
    cin >> cas;
    while (cas--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= n; ++i) g[i].clear();
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        dfs(1, 0);
        ll ans = INFLL;
        pos[1].emplace_back(0);
        ll cur = 0;
        for (int i = 0; i < (int)pos[1].size(); ++i) {
            ans = min(ans, cur + abs(a[1]) + pos[1][i] * 2);
            if (i < (int)pos[1].size() - 1)
                cur += (ll)(pos[1][i] - pos[1][i + 1]) * (i + 1);
        }
        cout << ans << "\n";
    }
    return 0;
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


1
4
1 -1 1 -1
1 2
2 3
3 4
*/