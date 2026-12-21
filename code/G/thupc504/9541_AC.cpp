#include <bits/stdc++.h>
#define PB push_back
#define EB emplace_back
using namespace std;

const int N = 300000;
vector<pair<int, int>> g[N + 5], rg[N + 5];

struct Edge {
    int u, v, w, id;
    bool operator<(const Edge &b) const {
        return w > b.w;
    }
};

bool vis[N + 5];
int cnt[N + 5];
void dfs(int u) {
    vis[u] = 1;
    cnt[u]++;
    for (auto &[v, eid] : g[u]) {
        if (!vis[v]) {
            dfs(v);
        }
    }
}

int fa[N + 5];
int findAnc(int x) {
    if (x == fa[x]) {
        return x;
    }
    return fa[x] = findAnc(fa[x]);
}

void solve() {
    int n, m;
    cin >> n >> m;

    vector<Edge> E;
    int ec = 0;
    for (int i = 1; i <= m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].EB(y, ec);
        rg[y].EB(x, ec);
        E.PB({x, y, w, ec});
        ec++;
    }

    int s, l, t = n + 1;
    cin >> s >> l;
    for (int i = 1; i <= l; i++) {
        int p;
        cin >> p;
        g[p].EB(t, ec);
        rg[t].EB(p, ec);
        E.PB({p, t, (int)2E9, ec});
        ec++;
    }

    dfs(s);
    memset(vis, 0, sizeof(vis));
    swap(g, rg);
    dfs(t);

    sort(E.begin(), E.end());
    long long sum = 0;
    iota(fa + 1, fa + n + 2, 1);
    for (auto &e : E) {
        if (cnt[e.u] < 2 || cnt[e.v] < 2) {
            continue;
        }

        int u = findAnc(e.u), v = findAnc(e.v);
        if (u != v) {
            fa[u] = v;
        } else {
            sum += e.w;
        }
    }

    cout << sum;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T = 1;
    while (T--) {
        solve();
    }
}