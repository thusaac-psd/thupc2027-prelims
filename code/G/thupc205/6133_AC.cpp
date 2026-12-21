#pragma region Head
#include <bits/stdc++.h>
#ifdef LOCAL
    #include "C:/OI/debug.h"
#else
    #define debug(...) void(0)
    #define dbg(...) void(0)
#endif
#define int long long
typedef long double ld; typedef __int128 i128; typedef unsigned int ull;
typedef std::pair<int,int> pii; typedef std::vector<int> vi;

#define __FILE_IO__(s) freopen(s".in","r",stdin), freopen(s".out","w",stdout)
#define all(x) x.begin(),x.end()
#define All(x) x.begin()+1,x.end()
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, l, r) for (int i = (l); i >= (r); --i)
#define eb emplace_back
#define pb push_back
#define fi first
#define se second

std::ostream &out = std::cout; std::istream &in = std::cin;
template<typename T> void ckmin(T &x,T y) {if(x > y) x = y;}
template<typename T> void ckmax(T &x,T y) {if(x < y) x = y;}
#pragma endregion

#pragma region DSU
struct DSU {
    std::vector<int> f, siz;
    DSU(int n) : f(n + 1), siz(n + 1, 1) { std::iota(f.begin(), f.end(), 0); }
    int find(int x) {
        while (x != f[x]) x = f[x] = f[f[x]];
        return x;
    }
    bool same(int x, int y) { return find(x) == find(y); }
    bool merge(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (siz[x] < siz[y]) std::swap(x, y);
        siz[x] += siz[y];
        f[y] = x;
        return true;
    }
    int size(int x) { return siz[find(x)]; }
};
#pragma endregion

const int N = 3e5 + 10;
vi e[N], g[N];
int f[N], t[N];
struct E { int u,v,w; };

void cal(vi ee[], vi q,int ok[]) {
    for(int x : q) ok[x] = 1;
    rep(i,0,(int)q.size()-1)
        for(int y : ee[q[i]])
            if(!ok[y]) {
                ok[y] = 1;
                q.eb(y);
            }
}

void solve() {
    int n, m, s, k; in >> n >> m;
    std::vector<E> ed(m);
    for(auto &[x,y,w] : ed) {
        in >> x >> y >> w;
        e[x].eb(y); g[y].eb(x);
    }
    in >> s >> k;
    vi q(k);
    for(int &x : q) in >> x;
    cal(e,{s},f), cal(g,q,t);
    DSU d(n);
    for(int x : q) d.merge(x,q[0]);
    sort(all(ed),[&](E a, E b){ return a.w > b.w; });
    int ans = 0;
    for(auto [x,y,w] : ed) {
        if(f[x] && t[y] && !d.merge(x,y)) ans += w;
    }
    out << ans << '\n';
}

#pragma region Tail
signed main() {
    // __FILE_IO__("a");
    std::ios::sync_with_stdio(0),in.tie(0);

    int T = 1;
    // in >> T;
    rep(_t,1,T) solve();

    return 0;  
}
#pragma endregion
