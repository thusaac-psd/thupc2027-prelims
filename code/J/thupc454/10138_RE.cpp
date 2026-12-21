#include<bits/stdc++.h>
using namespace std;
#define IOS ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr)
using ull = unsigned long long;
constexpr int MAXN = 2005, mod = 1e9 + 7;
inline void inc(int &x, int y) { (x += y) >= mod && (x -= mod); }
inline void dec(int &x, int y) { (x -= y) < 0 && (x += mod); }
inline int msub(int x, int y) { return x < y ? x + mod - y : x - y; }
inline void tim(int &x, int y) { x = (ull)x * y % mod; }
int n, k, K, rt, ans, a[MAXN], dep[MAXN];
int ord[MAXN];
int dp[MAXN], cnt[MAXN];
bool key[MAXN];
vector<int> G[MAXN];
void dfs(int u, int fa) {
    cnt[u] = 0, key[u] = false;
    if ((a[u] > a[rt] || (a[u] == a[rt] && u > rt)) && a[u] - a[rt] == dep[u] + k) {
        key[u] = true;
        if ((k & 1) || k > 0) inc(ans, 1);
    }
    ord[dep[u]] = u;
    if (key[u] && dep[u] >= K) ++cnt[ord[dep[u] - K + 1]];
    vector<int> pre, suf;
    pre.emplace_back(1), suf.emplace_back(1);
    for (int v : G[u]) if (v != fa) {
        dep[v] = dep[u] + 1;
        dfs(v, u);
        suf.emplace_back((ull)suf.back() * (cnt[v] + 1) % mod);
    }
    reverse(G[u].begin(), G[u].end());
    for (int v : G[u]) if (v != fa) pre.emplace_back((ull)pre.back() * (cnt[v] + 1) % mod);
    dp[u] = pre.back();
    auto P = pre.begin();
    auto Q = suf.rbegin();
    // cerr << rt << ' ' << u << ' ' << dp[u] << ' ' << pre.back() << '\n';
    for (int v : G[u]) if (v != fa) {
        ++Q;
        inc(dp[u], (ull)*P * *Q % mod * msub(dp[v], 1) % mod);
        ++P;
    }
    // if (rt == 3) cerr << rt << ' ' << u << ' ' << dp[u] << ' ' << pre.back() << '\n';
}
int cur;
void DFS(int u, int fa) {
    if ((a[u] > a[rt] || (a[u] == a[rt] && u > rt)) && a[u] - a[rt] == dep[u] + k) inc(ans, cur), tim(cur, 2);
    for (int v : G[u]) if (v != fa) {
        dep[v] = dep[u] + 1;
        DFS(v, u);
    }
    if ((a[u] > a[rt] || (a[u] == a[rt] && u > rt)) && a[u] - a[rt] == dep[u] + k) tim(cur, (mod + 1) >> 1);
}
int main() {
    IOS;
    int T; cin >> T;
    while (T--) {
        cin >> n >> k;
        for (int i = 1; i <= n; ++i) vector<int>().swap(G[i]);
        for (int i = 1, u, v; i < n; ++i) cin >> u >> v, G[u].emplace_back(v), G[v].emplace_back(u);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        ans = 0;
        K = -(k >> 1);
        if ((k & 1) || k > 0) K = mod;
        for (rt = 1; rt <= n; ++rt) {
            dep[rt] = 0;
            if (K) {
                dfs(rt, 0);
                inc(ans, dp[rt]);
            } else cur = 1, DFS(rt, 0), inc(ans, 1);
            // cerr << rt << ' ' << dp[rt] << '\n';
        }
        cout << ans << '\n';
    }
    return 0;
}