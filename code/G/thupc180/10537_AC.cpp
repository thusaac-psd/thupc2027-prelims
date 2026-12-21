#include<bits/stdc++.h>
using namespace std;
const int N = 3e5 + 10;
int n, m, S, k, vis1[N], vis2[N], fa[N], ok[N];
vector<int> G[N], E[N];
vector<array<int, 3> > edges;
void bfs(vector<int> st, int *vis, vector<int> *T) {
    fill(vis + 1, vis + 1 + n, 0);
    queue<int> q;
    for (int v : st) q.push(v), vis[v] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : T[u]) {
            if (!vis[v]) {
                vis[v] = 1;
                q.push(v);
            }
        }
    }
}
int find(int x) {
    if (fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}
int main() {
    cin.tie(0)->sync_with_stdio(false);
    cin >> n >> m;
    for (int i = 1, x, y, w; i <= m; i++) {
        cin >> x >> y >> w;
        edges.push_back({w, x, y});
        G[x].push_back(y);
        E[y].push_back(x);
    }
    cin >> S >> k;
    vector<int> arr;
    while (k--) {
        int x; cin >> x;
        arr.push_back(x);
        ok[x] = 1;
    }
    for (int i = 1; i <= n; i++) {
        fa[i] = i;
    }
    bfs({S}, vis1, G), bfs(arr, vis2, E);
    sort(edges.begin(), edges.end(), greater<>());
    long long ans = 0;
    for (auto [w, x, y] : edges) {
        if (!vis1[x] || !vis2[x] || !vis2[x] || !vis2[y]) continue;
        if (find(x) == find(y) || (ok[find(x)] && ok[find(y)])) ans += w;
        else {
            x = find(x), y = find(y);
            fa[y] = x;
            ok[x] |= ok[y];
        }
    }
    cout << ans << endl;
    return 0;
}