#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;

constexpr int MAXN = 3e5 + 5;
// constexpr ll MOD = 1e9 + 7;
// constexpr ll MOD = 998244353;
// constexpr ld EPS = 1e-12;
// constexpr double PI = acos(-1.0);

int fa[MAXN], sz[MAXN];

void dsu_init(int n) {
    for (int i = 1; i <= n; i++) {
        fa[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (x == fa[x]) return x;
    return fa[x] = find(fa[x]);
}

bool unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    if (sz[x] < sz[y]) swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}

struct edge {
    int u, v;
    ll w;
    edge() {}
    edge(int _u, int _v, ll _w) : u(_u), v(_v), w(_w) {}
};

bool operator< (const edge &a, const edge &b) {
    if (a.w != b.w) return a.w > b.w;
    if (a.u != b.u) return a.u < b.u;
    return a.v < b.v;
}

ll kruskal(int n, vector<edge> &edges) {
    sort(edges.begin(), edges.end());
    dsu_init(n);
    ll sum = 0;
    // int cnt = 0;
    for (auto const &e : edges) {
        if (unite(e.u, e.v)) {
            sum += e.w;
            // cnt++;
        }
    }
    // if (cnt != n - 1) return -1;
    return sum;
}

vector<int> g[MAXN], h[MAXN];
vector<edge> e, ee;
bool isq[MAXN], viss[MAXN], visq[MAXN];

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back(v);
        h[v].push_back(u);
        e.push_back(edge(u, v, w));
    }
    int s, l;
    queue<int> qq;
    cin >> s >> l;
    viss[s] = true;
    qq.push(s);
    while (!qq.empty()) {
        int u = qq.front();
        qq.pop();
        for (auto v : g[u]) {
            if (!viss[v]) {
                viss[v] = true;
                qq.push(v);
            }
        }
    }

    int t;
    for (int i = 0; i < l; i++) {
        int q;
        cin >> q;
        isq[q] = true;
        t = q;
        visq[q] = true;
        qq.push(q);
    }
    while (!qq.empty()) {
        int u = qq.front();
        qq.pop();
        for (auto v : h[u]) {
            if (!visq[v]) {
                visq[v] = true;
                qq.push(v);
            }
        }
    }

    ll sum = 0;
    for (auto a : e) {
        if (viss[a.u] && visq[a.v]) {
            int uu = isq[a.u] ? t : a.u;
            int vv = isq[a.v] ? t : a.v;
            ee.push_back(edge(uu, vv, a.w));
            sum += a.w;
        }
    }
    cout << sum - kruskal(n, ee) << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    // cin >> T;
    T = 1;
    while (T--) solve();
}
