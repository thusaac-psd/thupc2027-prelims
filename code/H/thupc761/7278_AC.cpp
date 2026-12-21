#include <bits/stdc++.h>

using namespace std;

long long gmax(long long& x, long long y) { return x = max(x, y); }
long long gmin(long long& x, long long y) { return x = min(x, y); }

class Solve {
    int n;
    vector<int> f;
    vector<vector<int>> e, son;
    vector<long long> a, fp, fn, gp, gn;

    void upd(long long a, long long& p, long long& n) {
        long long t = a - (p - n);
        if (t >= 0) p += t; else n += -t;
    }

    void dfs1(int x, int f) {
        son[x] = vector<int>(1);
        son[x].reserve(e[x].size() + !f);
        for (int u : e[x]) if (u != f) {
            son[x].push_back(u);
            dfs1(u, x);
            gmax(fp[x], fp[u]);
            gmax(fn[x], fn[u]);
        }
        upd(a[x], fp[x], fn[x]);
    }

    long long dfs2(int x, int f) {
        int m = son[x].size() - 1;
        vector<long long> pp(m + 1), ps(m + 2), np(m + 1), ns(m + 2);
        for (int i = 1; i <= m; ++i) {
            pp[i] = max(pp[i - 1], fp[son[x][i]]);
            np[i] = max(np[i - 1], fn[son[x][i]]);
        }
        for (int i = m; i; --i) {
            ps[i] = max(ps[i + 1], fp[son[x][i]]);
            ns[i] = max(ns[i + 1], fn[son[x][i]]);
        }

        long long ret = LLONG_MAX;
        if (f) {
            long long a1 = a[x], a2 = a[f], p1 = ps[1], n1 = ns[1], p2 = gp[x], n2 = gn[x];
            upd(a1, p1, n1); upd(a2, p2, n2);
            ret = max(p1, p2) + max(n1, n2);
        }
        upd(a[f], gp[x], gn[x]);
        gmin(ret, max(ps[1], gp[x]) + max(ns[1], gn[x]) +
                abs(a[x] - (max(ps[1], gp[x]) - max(ns[1], gn[x]))));
        for (int i = 1; i <= m; ++i) {
            int u = son[x][i];
            gp[u] = max(gp[x], max(pp[i - 1], ps[i + 1]));
            gn[u] = max(gn[x], max(np[i - 1], ns[i + 1]));
            gmin(ret, dfs2(u, x));
        }
        return ret;
    }

public:
    void solve() {
        scanf("%d", &n);
        e = son = vector<vector<int>>(n + 1);
        a = fp = fn = gp = gn = vector<long long>(n + 1);
        for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
        for (int i = 1; i < n; ++i) {
            int u, v; scanf("%d%d", &u, &v);
            e[u].push_back(v); e[v].push_back(u);
        }
        dfs1(1, 0);
        printf("%lld\n", dfs2(1, 0));
    }
};


int main() {
    int T; scanf("%d", &T);
    while (T--) { Solve().solve(); }
    return 0;
}