#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)

const int N = 15000000 + 10;
const int M = 1500000 + 10;
const int mod = 1e9 + 7;

int n, mn, cnt, ans;
uint8_t sz, vis[N << 1], val_t[N];
bool tag[N];

int root_ch[26];
int head_t[N], nxt_t[N]; // Trie 树（同时替代原 g[N]）
int head_f[N], nxt_f[N]; // Fail 树（替代原 f[N]）
int fl[N], fa[N], dep[N], ed[M];
int q[N << 1];           // 手写队列，build 和 bfs 复用

inline int find_ch(int u, uint8_t c) {
    if (!u) return root_ch[c];
    for (int v = head_t[u]; v; v = nxt_t[v])
        if (val_t[v] == c) return v;
    return 0;
}

void build() {
    int h = 0, t = 0;
    for (int v = head_t[0]; v; v = nxt_t[v]) q[t++] = v;
    while (h < t) {
        int u = q[h++];
        for (int v = head_t[u]; v; v = nxt_t[v]) {
            uint8_t c = val_t[v];
            int p = fl[u], to = 0;
            while (p) {
                to = find_ch(p, c);
                if (to) break;
                p = fl[p];
            }
            if (!to) to = root_ch[c];
            fl[v] = to;
            q[t++] = v;
        }
    }
    rep(i, 1, cnt) {
        nxt_f[i] = head_f[fl[i]];
        head_f[fl[i]] = i;
    }
}

bool bfs(int lim, bool rev) {
    int h = 0, t = 0;
    sz++;
    auto add = [&](int x) {
        if (vis[x] != sz) vis[x] = sz, q[t++] = x;
    };
    add(ed[1] << 1);
    while (h < t) {
        int x = q[h++], u = x >> 1;
        if (!rev) {
            if (!(x & 1)) {
                if (dep[fl[u]] >= lim) add(fl[u] << 1);
                add(u << 1 | 1);
            } else {
                for (int v = head_t[u]; v; v = nxt_t[v]) add(v << 1 | 1);
                if (tag[u]) add(u << 1);
            }
        } else {
            if (!(x & 1)) {
                for (int v = head_f[u]; v; v = nxt_f[v]) add(v << 1);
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
        for (char ch : s) {
            uint8_t c = ch - 'a';
            int v = find_ch(u, c);
            if (!v) {
                v = ++cnt;
                fa[v] = u;
                dep[v] = dep[u] + 1;
                val_t[v] = c;
                nxt_t[v] = head_t[u];
                head_t[u] = v;
                if (!u) root_ch[c] = v;
            }
            u = v;
        }
        tag[u] = 1, ed[i] = u;
    }
    if (n == 1) return cout << mn << '\n', void();
    build();
    int l = 0, r = mn, mid;
    while (l <= r) {
        if (mid = (l + r) >> 1, !mid || (bfs(mid, 0) && bfs(mid, 1)))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    while (t--) solve();
    return 0;
}