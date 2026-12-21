#include <bits/stdc++.h>
using namespace std;

const int N = 300000;

int n, m;
tuple<int, int, int> e[N + 10], g[N + 10];
vector<int> adj1[N + 10], adj2[N + 10];
int vis1[N + 10], vis2[N + 10], dsu[N + 10];

int find(int u) {
    return dsu[u] == u ? u : dsu[u] = find(dsu[u]);
}

bool merge(int u, int v) {
    u = find(u), v = find(v);
    if (u == v) return false;
    dsu[u] = v; return true;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v, w; cin >> u >> v >> w;
        e[i] = {u, v, w}, adj1[u].push_back(v), adj2[v].push_back(u);
    }

    queue<int> q1, q2;
    int st, l; cin >> st >> l; q1.push(st), vis1[st] = 1;
    iota(dsu + 1, dsu + n + 1, 1); int lst = 0;
    for (int i = 1; i <= l; ++i) {
        int x; cin >> x; q2.push(x), vis2[x] = 1;
        if (lst) merge(x, lst); lst = x;
    }

    while (!q1.empty()) {
        int u = q1.front(); q1.pop();
        for (int v : adj1[u]) if (!vis1[v]) vis1[v] = 1, q1.push(v);
    }
    while (!q2.empty()) {
        int u = q2.front(); q2.pop();   
        for (int v : adj2[u]) if (!vis2[v]) vis2[v] = 1, q2.push(v);
    }

    long long sum = 0; int tot = 0;
    for (int i = 1; i <= m; ++i) {
        auto [u, v, w] = e[i]; if (vis1[v] && vis2[u]) g[++tot] = {u, v, w}, sum += w;
    }
    sort(g + 1, g + tot + 1, [&](tuple<int, int, int> u, tuple<int, int, int> v) {
        return get<2>(u) > get<2>(v);
    });
    for (int i = 1; i <= tot; ++i) {
        auto [u, v, w] = g[i]; if (merge(u, v)) sum -= w;
    }
    cout << sum;

    return 0;
}