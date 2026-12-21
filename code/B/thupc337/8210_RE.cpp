#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define rep(i, a, b) for (int i = (a) ; i <= (b) ; i ++)
#define per(i, a, b) for (int i = (a) ; i >= (b) ; i --)

const int N = 1500000 + 10;
const int mod = 1e9 + 7;

int n, mn, cnt, ans, sz, ch[N][26], fl[N], fa[N], dep[N], ed[N], vis[N << 1];
bool tag[N];
vector<int> g[N], f[N];

void build() {
    queue<int> q;
    rep(c, 0, 25) if (ch[0][c]) q.push(ch[0][c]);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        rep(c, 0, 25)
            if (int &v = ch[u][c]) fl[v] = ch[fl[u]][c], q.push(v);
            else v = ch[fl[u]][c];
    }
    rep(i, 1, cnt) f[fl[i]].push_back(i);
}

bool bfs(int lim, bool rev) {
    queue<int> q;
    sz++;
    auto add = [&](int x) { if (vis[x] != sz) vis[x] = sz, q.push(x); };
    add(ed[1] << 1);
    while (!q.empty()) {
        int x = q.front(), u = x >> 1;
        q.pop();
        if (!rev) {
            if (!(x & 1)) {
                if (dep[fl[u]] >= lim) add(fl[u] << 1);
                add(u << 1 | 1);
            } else {
                for (int v : g[u]) add(v << 1 | 1);
                if (tag[u]) add(u << 1);
            }
        } else {
            if (!(x & 1)) {
                for (int v : f[u]) add(v << 1);
                if (tag[u]) add(u << 1 | 1);
            } else {
                if (dep[fa[u]] >= lim) add(fa[u] << 1 | 1);
                add(u << 1);
            }
        }
    }
    rep(i, 1, n) if (vis[ed[i] << 1] != sz) return 0;
    return 1;
}

void solve() {
    cin >> n;
    mn = mod;
    rep(i, 1, n) {
        string s;
        cin >> s;
        mn = min(mn, (int)s.size());
        int u = 0;
        for (char c : s) {
            int &v = ch[u][c - 'a'];
            if (!v) v = ++cnt, fa[v] = u, dep[v] = dep[u] + 1, g[u].push_back(v);
            u = v;
        }
        tag[u] = 1, ed[i] = u;
    }
    if (n == 1) return cout << mn << '\n', void();
    build();
    int l = 0, r = mn, mid;
    while (l <= r)
        if (mid = l + r >> 1, !mid || (bfs(mid, 0) && bfs(mid, 1))) ans = mid, l = mid + 1;
        else r = mid - 1;
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    while (t--) solve();
}