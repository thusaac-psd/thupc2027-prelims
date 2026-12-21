#include <bits/stdc++.h>
#define int long long
char *p1, *p2, buf[100000];
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar(); x *= f;
}
template <typename T> void write(T x) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[40], top(0);
    do Stack[++top] = x % 10; while (x /= 10);
    while (top) putchar(Stack[top--] | 48);
    putchar('\n');
}

const int N = 300005;
vector<int> e[N], ie[N]; int v2[N];
int n, m, x[N], y[N], w[N], id[N], ans, fa[N], ok[N], vis[N];

int findfa(int u) {
    return u == fa[u] ? u : fa[u] = findfa(fa[u]);
}

void bfs(int u) {
    vis[u] = 1;
    for (auto v : e[u])
        if (!vis[v]) bfs(v);
}

signed main() {
    read(n), read(m);
    for (int i = 1; i <= n; i++) fa[i] = i;
    for (int i = 1; i <= m; i++) {
        read(x[i]), read(y[i]), read(w[i]);
        ie[y[i]].push_back(x[i]);
        e[x[i]].push_back(y[i]);
        id[i] = i, ans += w[i];
    }
    sort(id + 1, id + m + 1, [&](int x, int y) {
        return w[x] > w[y];
    });
    int s; read(s);
    int l; read(l);
    bfs(s);
    queue<int> Q;
    while (l--) {
        int x; read(x);
        if (vis[x]) {
            ok[x] = 1;
            Q.push(x);
        }
    }
    while (!Q.empty()) {
        int u = Q.front(); Q.pop();
        v2[u] = 1;
        for (auto v : ie[u])
            if (!v2[v]) v2[v] = 1, Q.push(v);
    }
    for (int i = 1; i <= m; i++) {
        int u = x[id[i]], v = y[id[i]];
        if (!vis[u] || !vis[v]) {
            ans -= w[id[i]]; continue;
        }
        if (!v2[u] || !v2[v]) {
            ans -= w[id[i]]; continue;
        }
        u = findfa(u), v = findfa(v);
        if (u == v) continue;
        if (ok[u] && ok[v]) continue;
        ans -= w[id[i]];
        fa[u] = v, ok[v] |= ok[u];
    }
    write(ans);
    return 0;
}