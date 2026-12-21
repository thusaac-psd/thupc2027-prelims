#include <bits/stdc++.h>
#define int long long
char *p1, *p2, buf[100000];
#define all(x) x.begin(), x.end()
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

const int N = 200005;
vector<int> e[N];
int n, a[N], ans;

int f[N], g[N];
void dfs(int u, int fa) {
    f[u] = g[u] = 0;
    int &x = f[u];
    int &y = g[u];
    int son = 0;
    vector<int> wx, wy;
    for (auto v : e[u]) if (v ^ fa) {
        dfs(v, u), son++;
        wx.push_back(f[v]);
        wy.push_back(g[v]);
    }
    sort(all(wx)), sort(all(wy));
    if (son == 0) {
        if (a[u] > 0) g[u] = a[u];
        if (a[u] < 0) f[u] = -a[u];
        ans += f[u] + g[u];
        return ;
    }
    int tx = wx.back(), ty = wy.back();
    if (son >= 2) {
        int lx = 0, ly = 0;
        for (int i = 0; i < (int)son - 1; i++) {
            ans -= (wx[i] - lx) * (son - i - 1), lx = wx[i];
            ans -= (wy[i] - ly) * (son - i - 1), ly = wy[i];
        }
        x += wx[son - 2], y += wy[son - 2];
        tx -= wx[son - 2], ty -= wy[son - 2];
    }
    int cur = a[u] + x - y;
    if (cur > 0) { // add g
        int d = min(cur, ty);
        cur -= d, g[u] += d;
        g[u] += cur, ans += cur;
    }
    if (cur < 0) { // add f
        int d = min(-cur, tx);
        cur += d, f[u] += d;
        f[u] += -cur, ans += -cur;
    }
}

void solve() {
    read(n);
    for (int i = 1; i <= n; i++) read(a[i]);
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v; read(u), read(v);
        e[u].push_back(v), e[v].push_back(u);
    }
    ans = 0, dfs(1, 0);
    write(ans);
}

signed main() {
    int T; read(T);
    while (T--) solve();
    return 0;
}