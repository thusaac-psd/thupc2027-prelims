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
    vector<ll> del(n + 1);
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
        del[u] -= psum - pmx;
        ans -= nsum - nmx;
        del[u] -= nsum - nmx;
        ll w = pse - nse;
        ll npos = pse, nneg = nse;
        if (a[u] + w > 0) {
            ans += max(0ll, (a[u] + w) - (nmx - nse));
            del[u] += max(0ll, (a[u] + w) - (nmx - nse));
            nneg += a[u] + w;
            nmx = max(0ll, (nmx - nse) - (a[u] + w)) + nse;
        } else if (a[u] + w < 0) {
            ans += max(0ll, -(a[u] + w) - (pmx - pse));
            del[u] += max(0ll, -(a[u] + w) - (pmx - pse));
            npos += -(a[u] + w);
            pmx = max(0ll, (pmx - pse) + (a[u] + w)) + pse;
        }
        npos += min(pmx - pse, nmx - nse);
        nneg += min(pmx - pse, nmx - nse);
        dp[u][0] = npos;
        dp[u][1] = nneg;
    };
    dfs(dfs, 1, 0);
    ll res = ans;
    auto dfs2 = [&](auto&& dfs, int u, int p, ll f0, ll f1) -> void {
        {
            ans -= del[u];
            ll pmx = 0, pse = 0;
            ll nmx = 0, nse = 0;
            ll psum = 0, nsum = 0;
            for (auto v : g[u]) {
                if (v == p) {
                    continue;
                }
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
            if (f0 > pmx) {
                pse = pmx;
                pmx = f0;
            } else if (f0 > pse) {
                pse = f0;
            }
            if (f1 > nmx) {
                nse = nmx;
                nmx = f1;
            } else if (f1 > nse) {
                nse = f1;
            }
            psum += f0, nsum += f1;
            ans -= psum - pmx;
            ans -= nsum - nmx;
            ll w = pse - nse;
            if (a[u] + w > 0) {
                ans += max(0ll, (a[u] + w) - (nmx - nse));
            } else if (a[u] + w < 0) {
                ans += max(0ll, -(a[u] + w) - (pmx - pse));
            }
            res = max(res, ans);
        }
        int m = g[u].size();
        vector<ll> pre_pmx(m + 1), pre_pse(m + 1);
        vector<ll> suf_pmx(m + 2), suf_pse(m + 2);
        vector<ll> pre_nmx(m + 1), pre_nse(m + 1);
        vector<ll> suf_nmx(m + 2), suf_nse(m + 2);
        for (int i = 0; i < m; i++) {
            int v = g[u][i];
            pre_pmx[i + 1] = pre_pmx[i];
            pre_pse[i + 1] = pre_pse[i];
            pre_nmx[i + 1] = pre_nmx[i];
            pre_nse[i + 1] = pre_nse[i];
            if (v == p) {
                continue;
            }
            if (dp[v][0] > pre_pmx[i + 1]) {
                pre_pse[i + 1] = pre_pmx[i + 1];
                pre_pmx[i + 1] = dp[v][0];
            } else if (dp[v][0] > pre_pse[i + 1]) {
                pre_pse[i + 1] = dp[v][0];
            }
            if (dp[v][1] > pre_nmx[i + 1]) {
                pre_nse[i + 1] = pre_nmx[i + 1];
                pre_nmx[i + 1] = dp[v][1];
            } else if (dp[v][1] > pre_nse[i + 1]) {
                pre_nse[i + 1] = dp[v][1];
            }
        }
        for (int i = m - 1; i >= 0; i--) {
            int v = g[u][i];
            suf_pmx[i + 1] = suf_pmx[i + 2];
            suf_pse[i + 1] = suf_pse[i + 2];
            suf_nmx[i + 1] = suf_nmx[i + 2];
            suf_nse[i + 1] = suf_nse[i + 2];
            if (v == p) {
                continue;
            }
            if (dp[v][0] > suf_pmx[i + 1]) {
                suf_pse[i + 1] = suf_pmx[i + 1];
                suf_pmx[i + 1] = dp[v][0];
            } else if (dp[v][0] > suf_pse[i + 1]) {
                suf_pse[i + 1] = dp[v][0];
            }
            if (dp[v][1] > suf_nmx[i + 1]) {
                suf_nse[i + 1] = suf_nmx[i + 1];
                suf_nmx[i + 1] = dp[v][1];
            } else if (dp[v][1] > suf_nse[i + 1]) {
                suf_nse[i + 1] = dp[v][1];
            }
        }
        for (int i = 0; i < m; i++) {
            int v = g[u][i];
            if (v == p) {
                continue;
            }
            ll pmx = 0, pse = max(pre_pse[i], suf_pse[i + 2]);
            if (pre_pmx[i] > suf_pmx[i + 2]) {
                pmx = pre_pmx[i];
                pse = max(pse, suf_pmx[i + 2]);
            } else {
                pmx = suf_pmx[i + 2];
                pse = max(pse, pre_pmx[i]);
            }
            if (f0 > pmx) {
                pse = pmx;
                pmx = f0;
            } else if (f0 > pse) {
                pse = f0;
            }
            ll nmx = 0, nse = 0;
            if (pre_nmx[i] > suf_nmx[i + 2]) {
                nmx = pre_nmx[i];
                nse = max(nse, suf_nmx[i + 2]);
            } else {
                nmx = suf_nmx[i + 2];
                nse = max(nse, pre_nmx[i]);
            }
            if (f1 > nmx) {
                nse = nmx;
                nmx = f1;
            } else if (f1 > nse) {
                nse = f1;
            }
            ll w = pse - nse;
            ll npos = pse, nneg = nse;
            if (a[u] + w > 0) {
                nneg += a[u] + w;
                nmx = max(0ll, (nmx - nse) - (a[u] + w)) + nse;
            } else if (a[u] + w < 0) {
                npos += -(a[u] + w);
                pmx = max(0ll, (pmx - pse) + (a[u] + w)) + pse;
            }
            npos += min(pmx - pse, nmx - nse);
            nneg += min(pmx - pse, nmx - nse);
            dfs(dfs, v, u, npos, nneg);
        }
    };
    dfs2(dfs2, 1, 0, 0, 0);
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