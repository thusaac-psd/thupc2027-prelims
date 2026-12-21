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
const ll N = 2e6 + 10, inf = 1e18;

ll w[N], mx[N], cmx[N], n, T, fa[N], ord[N]; // _114, _514;
vector<int> E[N];

// auto dfs(int u, int fa) {
//     // w1[u] = max(w[u], 0), w2[u] = max(-w[u], 0);
//     // _114 += (!fa ? w1[u] : max(w1[u] - w1[fa], 0));
//     // _514 += (!fa ? w2[u] : max(w2[u] - w2[fa], 0));
//     if (E[u].size() == 1 && fa) return;
//     for (auto &v : E[u]) {
//         if (v == fa) continue;
//         dfs(v, u);
//     }
// }

auto pushup(int u, ll lim) {
    if (lim > mx[u]) cmx[u] = mx[u], mx[u] = lim;
    else cmx[u] = max(cmx[u], lim);
}

auto sol() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> w[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v, E[u].emplace_back(v), E[v].emplace_back(u);
    }
    int thu = 1;
    queue<int> Q;
    Q.emplace(1);
    while (!Q.empty()) {
        auto u = Q.front(); Q.pop();
        ord[thu++] = u;
        for (auto &v : E[u]) if (v != fa[u]) {
            fa[v] = u;
            Q.emplace(v);
        }
    }
    for (int v, i = n; i >= 1; --i) {
        v = ord[i];
        ll mi = max(0ll, -w[v]);
        auto p = max(mi, mx[v]), pp = max(mi, cmx[v]);
        auto d = w[v] - w[fa[v]];
        // wo si kao
        auto L = pp + min(0ll, d), R = p + max(0ll, d);
        pushup(fa[v], L), pushup(fa[v], R);
    }
    cout << max(0ll, mx[0]) + max(0ll, cmx[0]) << "\n";
    for (int i = 0; i <= n; ++i) E[i].clear(), mx[i] = cmx[i] = -inf;
    // dfs(1, 0);
    // cout << _114 + _514 << "\n";
    // for (int i = 1; i <= n; ++i) E[i].clear();
    // _114 = _514 = 0;
}

auto main() -> signed {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    cin >> T; while (T--) sol();
}