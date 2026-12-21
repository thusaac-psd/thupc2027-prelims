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

const int N = 2e6 + 10;
int n;
ll a[N], f[N], g[N];
// f : -1, g : +1
vect<int> t[N];
ll ans;
void dfs(int u, int fa = -1) {
    vect<int> b{0, 0}, c{0, 0};
    for(auto v : t[u]) if(v != fa) {
        dfs(v, u);
        b += f[v], c += g[v];
    }
    sort(all(b)), sort(all(c));
    a[u] -= f[u] = b.back();
    a[u] += g[u] = c.back();
    f[u] += max(a[u], 0ll), g[u] += max(-a[u], 0ll);
    ll t = min(f[u] - b.end()[-2], g[u] - c.end()[-2]);
    ans += t, f[u] -= t, g[u] -= t;
    // cerr << u << " " << f[u] << " " << g[u] << " " << t << "\n";
}
void work() {
    cin >> n;
    For(i, 1, n) cin >> a[i];
    For(i, 1, n) t[i] = {};
    For(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        t[u] += v; t[v] += u;
    }
    ans = 0;
    dfs(1);
    ans += f[1] + g[1];
    cout << ans << "\n";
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
    mtc();
}