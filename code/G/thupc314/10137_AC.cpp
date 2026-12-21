#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>
#include <queue>
using namespace std;

using i32 = int;
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;

template<typename T> using vec = vector<T>;

struct DSU
{
    vec<u32> fa;
    DSU(u32 n): fa(n) { for (u32 i = 0; i < n; i++) fa[i] = i; }
    u32 gtf(u32 x) { while (x != fa[x]) x = fa[x] = fa[fa[x]]; return x; }
    bool in_same(u32 x, u32 y) { return gtf(x) == gtf(y); }
    void merge(u32 x, u32 y)
    {
        x = gtf(x), y = gtf(y);
        if (x != y) fa[x] = y;
    }
};

struct Edge
{
    u32 u, v, w;
    Edge(u32 _u, u32 _v, u32 _w): u(_u), v(_v), w(_w) { }
    bool operator<(const Edge &e) const {
        return w > e.w;
    }
};

signed main() 
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    u32 n, m;
    cin >> n >> m;

    vec<vec<pair<u32, u32>>> g(n), ig(n);

    for (u32 i = 0, u, v, w; i < m; i++) {
        cin >> u >> v >> w;
        --u, --v;
        g[u].emplace_back(v, w);
        ig[v].emplace_back(u, w);
    }

    vec<bool> acg(n), acig(n);

    u32 s, l;
    cin >> s >> l;
    --s;
    vec<u32> Q(l);
    for (auto &i: Q) cin >> i, --i;

    queue<u32> q;
    q.emplace(s);
    acg[s] = true;

    while (!q.empty()) {
        u32 x = q.front();
        q.pop();
        for (auto [v, w]: g[x]) {
            if (!acg[v]) {
                q.emplace(v);
                acg[v] = true;
            }
        }
    }

    for (u32 p: Q) {
        q.emplace(p);
        acig[p] = true;
    }

    while (!q.empty()) {
        u32 x = q.front();
        q.pop();
        for (auto [v, w]: ig[x]) {
            if (!acig[v]) {
                q.emplace(v);
                acig[v] = true;
            }
        }
    }

    DSU d(n);

    for (u32 i = 0; i + 1 < l; i++) {
        d.merge(Q[i], Q[i + 1]);
    }

    vec<Edge> e;

    u64 ans = 0;

    for (u32 i = 0; i < n; i++) {
        // cout << int(acg[i]) << int(acig[i]) << endl;
        if (acg[i] && acig[i]) {
            for (auto [v, w]: g[i]) {
                if (acg[v] && acig[v]) {
                    e.emplace_back(i, v, w);
                    ans += w;
                }
            }
        }
    }

    sort(e.begin(), e.end());

    for (auto [u, v, w]: e) {
        if (!d.in_same(u, v)) {
            ans -= w;
            d.merge(u, v);
        }
    }

    cout << ans << endl;

    return 0;
}

/*
5 4
1 2 4
1 3 7
1 4 100
4 5 100
1 2
2 3
*/