#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define eb emplace_back

const ll N = 3e5 + 5;
const ll inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll n, m, s, l;
vector<int> g[2][N];
bool vis[2][N];

ll ans = 0;

queue<int> q;

struct Edge {
    int x, y, w;
} e[N];
bool operator<(Edge a, Edge b) {
    return a.w > b.w;
}

int fa[N], sz[N];
int fnd(int x) {
    return fa[x] == x ? x : fa[x] = fnd(fa[x]);
}
bool unn(int x, int y) {
    x = fnd(x), y = fnd(y);
    if (x == y)
        return 0;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x, sz[x] += sz[y];
    return 1;
}
void bfs(int op) {
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int i: g[op][x]) {
            if (vis[op][i])
                continue;
            vis[op][i] = 1;
            q.push(i);
        }
    }
}

void slv() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        fa[i] = i, sz[i] = 1;
    for (int i = 1, u, v, w; i <= m; i++) {
        cin >> u >> v >> w;
        e[i] = {u, v, w};
        g[0][u].pb(v);
        g[1][v].pb(u);
    }
    cin >> s >> l;
    vis[0][s] = 1;
    q.push(s);
    bfs(0);
    int t = 0;
    for (int i = 1, x; i <= l; i++) {
        cin >> x;
        if (!t)
            t = x;
        else
            unn(t, x);
        vis[1][x] = 1, q.push(x);
    }
    bfs(1);
    sort(e + 1, e + m + 1);
    for (int i = 1; i <= m; i++) {
        auto [x, y, w] = e[i];
        if (!vis[0][x] || !vis[1][y])
            continue;
        if (!unn(x, y))
            ans += w;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    ll T = 1;
    // cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    return 0;
}