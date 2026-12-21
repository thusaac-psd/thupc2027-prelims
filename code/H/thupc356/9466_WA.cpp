/*丛雨天下第一Ciallo～(∠・ω< )⌒☆*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
using ld = long double;
using pii = pair<int, int>;
using tiii = tuple<int, int, int>;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const int mod = 998244353;
const int MOD = 1e9 + 7;
const ld EPS = 1e-12;
const ld PI = acos(-1);
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ll ans = 0;
    vector dp(n + 1, vector<ll>(2));
    auto dfs = [&](auto&& dfs, int u, int p) -> void {
        ll pmx = 0, pse = 0;
        ll nmx = 0, nse = 0;
        ll psum = 0, nsum = 0;
        for (auto v : g[u]) {
            if (v == p) {
                continue;
            }
            dfs(dfs, v, u);
            if (dp[v][0] > pmx) {
                pse = pmx;
                pmx = dp[v][0];
            } else if (dp[v][0] > pse) {
                pse = dp[v][0];
            }
            psum += dp[v][0];
            if (dp[v][1] > nmx) {
                nse = nmx;
                nmx = dp[v][1];
            } else if (dp[v][1] > nse) {
                nse = dp[v][1];
            }
            nsum += dp[v][1];
        }
        ans -= psum - pmx;
        ans -= nsum - nmx;
        ll w = pse - nse;
        ll npos = pse, nneg = nse;
        if (a[u] + w > 0) {
            ans += max(0ll, (a[u] + w) - (nmx - nse));
            nneg += a[u] + w;
            nmx = max(0ll, (nmx - nse) - (a[u] + w)) + nse;
        } else if (a[u] + w < 0) {
            ans += max(0ll, -(a[u] + w) - (pmx - pse));
            npos += -(a[u] + w);
            pmx = max(0ll, (pmx - pse) + (a[u] + w)) + pse;
        }
        npos += min(pmx - pse, nmx - nse);
        nneg += min(pmx - pse, nmx - nse);
        dp[u][0] = npos;
        dp[u][1] = nneg;
    };
    ll res = INF;
    for (int i = 1; i < 10; i++) {
        ans = 0;
        int s = rng() % n + 1;
        shuffle(g[s].begin(), g[s].end(), rng);
        dfs(dfs, rng() % n + 1, 0);
        res = min(res, ans);
    }
    dfs(dfs, 1, 0);
    cout << res << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt = 1;
    cin >> tt;
    while (tt--) {
        solve();
    }
    return 0;
}