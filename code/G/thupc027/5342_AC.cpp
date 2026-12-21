#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

const int N = 3e5 + 5, M = 6e5 + 5, INF = 0x3f3f3f3f;

int n, m, s, t, l;
vector<pair<int, int> > to[N], rto[N];
vector<tuple<int, int, int> > e;
int vis[N], st[N];
int fa[N];

inline void DFS(int u) {
    vis[u] = 1;
    for (auto &[v, w] : to[u]) {
        if (vis[v]) continue;
        vis[v] = 1;
        DFS(v);
    }
}
inline void RDFS(int u) {
    st[u] = 1;
    for (auto &[v, w] : rto[u]) {
        if (st[v]) continue;
        st[v] = 1;
        RDFS(v);
    }
}

inline int gfa(int i) {
    return i == fa[i] ? i : fa[i] = gfa(fa[i]);
}
inline LL Kruskal() {
    LL ans = 0;
    sort(e.begin(), e.end());
    reverse(e.begin(), e.end());
    for (auto [w, u, v] : e) {
        u = gfa(u), v = gfa(v);
        if (u != v) {
            fa[u] = v;
            ans += w;
        }
    }
    return ans;
}

inline void Solve() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n + 1; i ++ ) {
        to[i].clear();
        vis[i] = st[i] = 0;
        fa[i] = i;
    }
    e.clear();
    for (int i = 1; i <= m; i ++ ) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        to[u].emplace_back(v, w);
        rto[v].emplace_back(u, w);
    }
    scanf("%d%d", &s, &l);
    t = n + 1;
    for (int i = 1; i <= l; i ++ ) {
        int c;
        scanf("%d", &c);
        to[c].emplace_back(t, INF);
        rto[t].emplace_back(c, INF);
    }
    DFS(s);
    RDFS(t);
    LL ans = 0;
    for (int u = 1; u <= n + 1; u ++ )
        for (auto &[v, w] : to[u])
            if (vis[u] && st[v]) {
                // fprintf(stderr, "!%d %d %d\n", u, v, w);
                ans += w;
                e.emplace_back(w, u, v);
            }
    ans -= Kruskal();
    printf("%lld\n", ans);
}

int main() {
    Solve();
    return 0;
}