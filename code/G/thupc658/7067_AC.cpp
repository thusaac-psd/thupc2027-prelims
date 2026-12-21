#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int MAXN = 3e5 + 10;
int n, m, s, qu[MAXN], hd, tl;
void bfs(const vector<int> &sta, vector<pair<int, int>> g[], bool vis[]) {
    hd = 1;
    tl = 0;
    for (auto i : sta) {
        vis[i] = true;
        qu[++tl] = i;
    }
    while (hd <= tl) {
        int u = qu[hd++];
        for (auto [v, w] : g[u]) {
            if (!vis[v]) {
                vis[v] = true;
                qu[++tl] = v;
            }
        }
    }
}
bool vis1[MAXN], vis2[MAXN];
vector<pair<int, int>> g[MAXN];
vector<pair<int, int>> rg[MAXN];
namespace dsu {
int fa[MAXN];
void init() {
    iota(fa + 1, fa + n + 1, 1);
}
int find(int x) {
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}
bool merge(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    fa[x] = y;
    return true;
}
}  // namespace dsu
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        rg[v].emplace_back(u, w);
    }
    int num;
    cin >> s >> num;
    vector<int> fin(num);
    for (auto &i : fin) cin >> i;
    bfs({s}, g, vis1);
    bfs(fin, rg, vis2);
    vector<tuple<int, int, int>> edg;
    for (int u = 1; u <= n; ++u) {
        if (!vis1[u] || !vis2[u]) continue;
        for (auto [v, w] : g[u]) {
            if (vis1[v] && vis2[v]) {
                edg.emplace_back(w, u, v);
            }
        }
    }
    dsu::init();
    sort(edg.begin(), edg.end(), greater<>{});
    for (int i = 0; i + 1 < (int)fin.size(); ++i) {
        dsu::merge(fin[i], fin[i + 1]);
    }
    ll sum = 0;
    for (auto [w, u, v] : edg) sum += w;
    for (auto [w, u, v] : edg) {
        if (dsu::merge(u, v)) sum -= w;
    }
    cout << sum << "\n";
    return 0;
}