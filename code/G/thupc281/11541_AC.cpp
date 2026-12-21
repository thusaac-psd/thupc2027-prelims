#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <vector>

#define int long long

using std::cin;
using std::cout;
using std::queue;
using std::sort;
using std::vector;

const int N = 3e5, M = 3e5;

int n, m;
int s, l;
int q[N + 10];
bool vis1[N + 10], vis2[N + 10];

struct edge {
    edge() {}
    edge(int v, int w) : v(v), w(w) {}
    int v, w;
};

struct edge2 {
    edge2() {}
    edge2(int u, int v, int w) : u(u), v(v), w(w) {}
    bool operator<(edge2 b) const { return w > b.w; }
    int u, v, w;
};

vector<edge> e[M + 10], ee[M + 10];
edge2 e2[M + 10];
int len, ans;
int fa[N + 10];

int getfa(int x)
{
    if (x == fa[x]) return x;
    return fa[x] = getfa(fa[x]);
}

void bfs1()
{
    queue<int> q;
    q.push(s);
    vis1[s] = true;
    while (!q.empty())
    {
        int fr = (fr = q.front(), q.pop(), fr);
        for (auto [v, w] : e[fr])
        {
            if (vis1[v]) continue;
            vis1[v] = true;
            q.push(v);
        }
    }
}
void bfs2()
{
    queue<int> q;
    for (int i = 1; i <= l; i++) q.push(::q[i]), vis2[::q[i]] = true;
    while (!q.empty())
    {
        int fr = (fr = q.front(), q.pop(), fr);
        for (auto [v, w] : ee[fr])
        {
            if (vis2[v]) continue;
            vis2[v] = true;
            q.push(v);
        }
    }
}

signed main()
{
    cin >> n >> m;
    for (int i = 1, x, y, w; i <= m; i++) cin >> x >> y >> w, e[x].push_back(edge(y, w)), ee[y].push_back(edge(x, w));
    cin >> s >> l;
    for (int i = 1; i <= l; i++) cin >> q[i];
    bfs1(), bfs2();
    // for (int i = 1; i <= n; i++) std::cerr << vis1[i] << ' ' << vis2[i] << '\n';
    for (int i = 1; i <= n; i++)
    {
        if (!(vis1[i] && vis2[i])) continue;
        for (auto [v, w] : e[i])
        {
            if (!(vis1[v] && vis2[v])) continue;
            e2[++len] = edge2(i, v, w);
            ans += w;
        }
    }
    for (int i = 1; i <= n; i++) fa[i] = i;
    for (int i = 1; i <= l; i++) fa[q[i]] = 0;
    sort(e2 + 1, e2 + 1 + len);
    for (int i = 1; i <= len; i++)
    {
        int u = e2[i].u, v = e2[i].v, w = e2[i].w;
        // std::cerr << u << v << w << '\n';
        if (getfa(u) != getfa(v))
        {
            fa[getfa(u)] = getfa(v);
            ans -= w;
        }
    }
    cout << ans << '\n';
    return 0;
}