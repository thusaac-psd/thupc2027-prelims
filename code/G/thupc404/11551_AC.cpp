#include <bits/extc++.h>
#define sfr return cerr << "safe\n", 0;
#define sfv return cerr << "safe\n", void();
using namespace std;
using namespace __gnu_pbds;
using ll = long long;
using i128 = __int128;
using pr = pair<int, int>;
using prt = tuple<int, int>;
using tpt = tuple<int, int, int>;
using rbT = tree<pr, null_type, less<pr>, rb_tree_tag, tree_order_statistics_node_update>;
const int N = 3e5 + 10;

struct DSU {
    int fa[N], siz[N];
    stack<pr> que;
    auto init(int l, int r, int st) { iota(fa + l, fa + l + r, st), fill(siz + l, siz + l + r, 1); }
    auto fddroad(int u) -> int { return fa[u] == u ? u : fa[u] = fddroad(fa[u]); }
    auto fd(int u) -> int { return fa[u] == u ? u : fd(fa[u]); }
    auto mgdroad(int u, int v) { u = fddroad(u), v = fddroad(v); if (u != v) { if (siz[u] > siz[v]) swap(u, v); fa[u] = v, siz[v] += siz[u]; que.emplace(u, v); return 1; } return 0; }
    auto mg(int u, int v) { u = fd(u), v = fd(v); if (u != v) { if (siz[u] > siz[v]) swap(u, v); fa[u] = v, siz[v] += siz[u]; que.emplace(u, v); return 1; } return 0; }
    auto bk(int lim) { while (que.size() > lim) { auto [u, v] = que.top(); que.pop(); siz[v] -= siz[u], fa[u] = u; } }
} dsu;

int n, m, Q[N], q[N], tmp;
vector<int> E[2][N];
bool nmsl[2][N];

auto bfs(int tag) {
    for (int i = 1; i <= tmp; ++i) nmsl[tag][q[i]] = 1;
    for (int i = 1; i <= tmp; ++i) {
        for (auto &x : E[tag][q[i]]) {
            if (!nmsl[tag][x]) nmsl[tag][x] = 1, q[++tmp] = x;
        }
    }
}

auto main() -> signed {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    vector<tpt> edg;
    cin >> n >> m;
    dsu.init(1, n, 1);
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        E[0][u].emplace_back(v), E[1][v].emplace_back(u);
        edg.emplace_back(w, u, v);
    }
    int s, l; cin >> s >> l;
    for (int i = 1; i <= l; ++i) cin >> Q[i], q[i] = Q[i]; // xie queue hui da chang shu
    tmp = l, bfs(1);
    tmp = 1, q[1] = s, bfs(0);
    for (int i = 1; i <= l; ++i) dsu.mgdroad(Q[i], Q[1]);
    sort(edg.begin(), edg.end(), greater<tpt>()); ll ans = 0;
    for (auto &[w, u, v] : edg) {
        if (!nmsl[0][u] || !nmsl[1][v]) continue;
        if (!dsu.mgdroad(u, v)) ans += w; else dsu.mgdroad(u, v);
    }
    cout << ans << "\n";
}

// RP++