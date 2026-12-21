#include <bits/stdc++.h>
#define For(i, l, r) for(int i = l, i##_e = r; i <= i##_e; ++i)
#define rFor(i, r, l) for(int i = r, i##_e = l; i >= i##_e; --i)
#define y0 y_zero
#define y1 y_one
#define all(a) a.begin(), a.end()
#define cmin(a, b) a = min<remove_reference<decltype(a)>::type>(a, b)
#define cmax(a, b) a = max<remove_reference<decltype(a)>::type>(a, b)
#define vect basic_string
#define mtc() \
    int T;    \
    cin >> T; \
    while(T--) work();
// #define ensure(_) ((_) || (__builtin_unreachable(),0))
using namespace std;
using u32 = unsigned;
using i64 = long long;
using ll = long long;
using u64 = unsigned long long;
using ull = unsigned long long;
#if __SIZEOF_POINTER__ == 8
using i128 = __int128;
using u128 = __uint128_t;
#endif
using db = long double;
using pii = array<int, 2>;
using pll = array<ll, 2>;
using a3 = array<int, 3>;
using a4 = array<int, 4>;
using a5 = array<int, 5>;

const int N = 6e5 + 10, Z = 1e9 + 1;
int n, m;
vect<int> t1[N], t2[N];
bool f[N], g[N];
void bfs(vect<int> t[N], bool f[N], int s) {
    queue<int> q;
    f[s] = 1, q.push(s);
    while(q.size()) {
        int u = q.front(); q.pop();
        for(auto v : t[u]) if(!f[v]) f[v] = 1, q.push(v);
    }
}
int fa[N];
int fd(int u) {
    return fa[u] == u ? u : fa[u] = fd(fa[u]);
}
int main() {
#ifdef LOCAL
    freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    // freopen(".debug", "w", stderr);
#endif
#ifndef with_buffer
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m;
    vect<a3> e;
    For(i, 1, m) {
        int u, v, w; cin >> u >> v >> w;
        t1[u] += v, t2[v] += u;
        e += a3{w, u, v};
    }
    int s, len; cin >> s >> len;
    For(i, 1, len) {
        int x; cin >> x;
        t1[x] += n + 1, t2[n + 1] += x;
        e += a3{Z + 1, x, n + 1};
    }
    bfs(t1, f, s), bfs(t2, g, n + 1);
    sort(all(e), greater<>());
    ll ans = 0;
    For(i, 1, n + 1) fa[i] = i;
    for(auto [w, u, v] : e) if(f[u] && g[v]) {
        if(fd(u) != fd(v)) {
            fa[fd(u)] = fd(v);
        } else {
            ans += w;
        }
    }
    cout << ans << "\n";
}