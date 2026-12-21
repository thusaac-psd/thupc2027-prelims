#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define rep(i, a, b) for (int i = (a) ; i <= (b) ; i ++)
#define per(i, a, b) for (int i = (a) ; i >= (b) ; i --)

const int N = 1.5e7 + 10, M = 1.5e6 + 10, inf = 1e9 + 7;

static char buf[1 << 20], *p1 = buf, *p2 = buf;
inline char gc() {
    return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? 0 : *p1 ++;
}
inline int rd() {
    int x = 0; char c = gc();
    while (c < '0' || c > '9') c = gc();
    while (c >= '0' && c <= '9') x = x * 10 + (c ^ 48), c = gc();
    return x;
}

int n, mn = inf, cnt, idx, ans;
int hd[N], nx[N], fl[N], dep[N], ed[M], q[N], bhd[(N >> 1) + 10], bnx[N], ch[M][26];
unsigned short cr[N], fg[N];

inline int fnd(int u, unsigned short c) {
    if (bnx[u]) return ch[bnx[u]][c];
    return hd[u] && cr[hd[u]] == c ? hd[u] : 0;
}

void bld() {
    int h = 0, t = 0;
    for (int v = hd[0]; v; v = nx[v]) q[t ++] = v;
    while (h < t) {
        int u = q[h ++];
        for (int v = hd[u]; v; v = nx[v]) {
            unsigned short c = cr[v]; int p = fl[u], to = 0;
            while (p && !(to = fnd(p, c))) p = fl[p];
            fl[v] = to ? to : fnd(0, c), q[t ++] = v;
        }
    }
}

int wrk(int lim, bool rev) {
    int h = 0, t = 0, ptr = 1, l = lim;
    unsigned short m1 = rev ? 4 : 2, m2 = rev ? 2 : 4;
    auto jmp = [&](int u) {
        while (u && !(fg[u] & m1)) {
            fg[u] |= m1;
            if (dep[u] < l) { bnx[u] = bhd[dep[u]], bhd[dep[u]] = u; break; }
            if (!(fg[u] & m2)) fg[u] |= m2, q[t ++] = u;
            u = fl[u];
        }
    };
    if (!rev) jmp(ed[1]);
    else fg[ed[1]] |= 2, q[t ++] = ed[1];
    for (; l >= 1; l --) {
        for (int u = bhd[l]; u; u = bnx[u]) {
            if (!(fg[u] & m2)) fg[u] |= m2, q[t ++] = u;
            jmp(fl[u]);
        }
        while (h < t) {
            int u = q[h ++];
            if (fg[u] & 1) jmp(u);
            for (int v = hd[u]; v; v = nx[v]) if (!(fg[v] & m2)) fg[v] |= m2, q[t ++] = v;
        }
        while (ptr <= n && (fg[ed[ptr]] & 2)) ptr ++;
        if (ptr > n) return l;
    }
    return 0;
}

void solve() {
    n = rd();
    rep(i, 1, n) {
        char c = gc();
        while (c < 'a' || c > 'z') c = gc();
        int u = 0, len = 0;
        while (c >= 'a' && c <= 'z') {
            unsigned short d = c - 'a'; int v = fnd(u, d);
            if (!v) {
                v = ++ cnt, dep[v] = dep[u] + 1, cr[v] = d;
                if (hd[u]) {
                    if (!bnx[u]) bnx[u] = ++ idx, ch[idx][cr[hd[u]]] = hd[u];
                    ch[bnx[u]][d] = v;
                }
                nx[v] = hd[u], hd[u] = v;
            }
            u = v, len ++, c = gc();
        }
        mn = min(mn, len), fg[u] |= 1, ed[i] = u;
    }
    if (n == 1) return cout << mn << '\n', void();
    bld();
    ans = wrk(mn, 0);
    if (ans) {
        rep(i, 1, cnt) fg[i] &= 1;
        rep(u, 0, cnt) for (int v = hd[u]; v; v = nx[v]) q[v] = u;
        rep(i, 0, ans) bhd[i] = 0;
        rep(i, 0, cnt) hd[i] = 0;
        rep(i, 1, cnt) nx[i] = hd[fl[i]], hd[fl[i]] = i;
        rep(i, 1, cnt) fl[i] = q[i];
        ans = wrk(ans, 1);
    }
    cout << ans << '\n';
}

signed main() {
    int t = 1;
    while (t --) solve();
}