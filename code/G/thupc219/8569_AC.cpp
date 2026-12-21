#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int maxn = 300005;
int n, m, u, v, w, s, l, t, q[maxn], fa[maxn], vis[maxn];
int fd(int x) {
    return fa[x] == x ? x : fa[x] = fd(fa[x]);
}
struct edge
{
    int u, v, w, vis;
    edge(int uu = 0, int vv = 0, int ww = 0, int vi = 0) {
        u = uu;v = vv;w = ww;vis = vi;
    }
    bool const operator < (edge& rhs) const {
        return w > rhs.w;
    }
}edges[maxn];
vector<int>G[maxn], invG[maxn];
long long ans;
void bfs(queue<int>Q, int k) {
    while (!Q.empty()) {
        int u = Q.front(), sz = k == 1 ? G[u].size() : invG[u].size();Q.pop();
        for (int i = 0;i < sz;i++) {
            if (k == 1) {
                edge& e = edges[G[u][i]];
                e.vis |= k;
                if (!vis[e.v]) {
                    vis[e.v] = 1;
                    Q.push(e.v);
                }
            }
            else {
                edge& e = edges[invG[u][i]];
                e.vis |= k;
                if (!vis[e.u]) {
                    vis[e.u] = 1;
                    Q.push(e.u);
                }
            }
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1;i <= n;i++) { fa[i] = i; }
    for (int i = 1;i <= m;i++) {
        cin >> u >> v >> w;
        edges[i] = edge(u, v, w, 0);
        G[u].push_back(i);
        invG[v].push_back(i);
    }
    cin >> s >> l;
    for (int i = 1;i <= l;i++) {
        cin >> t;q[t] = 1;
    }
    queue<int>Q;Q.push(s);vis[s] = 1;bfs(Q, 1);
    queue<int>Q2;
    for (int i = 1;i <= n;i++) {
        if (q[i]) { Q2.push(i); vis[i] = 1; fa[i] = t; }
        else { vis[i] = 0; }
    }
    bfs(Q2, 2);
    sort(edges + 1, edges + m + 1);
    for (int i = 1;i <= m;i++) {
        if (edges[i].vis != 3) { continue; }
        ans += edges[i].w;
        int u = fd(edges[i].u), v = fd(edges[i].v);
        if (u != v) {
            ans -= edges[i].w;
            fa[v] = u;
        }
    }
    cout << ans << endl;
}

