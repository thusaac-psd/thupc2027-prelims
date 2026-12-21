#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using ld = long double;

#ifndef ONLINE_JUDGE
#define LOCAL
#endif

#define MULTI_TEST

#ifdef LOCAL
template <class... Args>
void debug_out(const Args&... args) {
    ((cerr << args << ", "), ...);
}
#define debug(...)                             \
    do {                                       \
        cerr << "[" << #__VA_ARGS__ << "] = "; \
        debug_out(__VA_ARGS__);                \
        cerr << "\n";                          \
    } while (0)
#else
#define debug(...) ((void)0)
#endif

// i love dapingguo8

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto dfs = [&](auto& self, int u, int fa) -> pair<ll, ll> {
        ll hi = max(0LL, a[u]);
        ll lo = hi;

        auto upd = [&](ll x) {
            if (x > hi)
                lo = hi, hi = x;
            else
                lo = max(x, lo);
        };

        for (int v : g[u]) {
            if (v == fa) continue;

            auto [h, l] = self(self, v, u);
            ll d = a[v] - a[u];

            upd(h - min(0LL, d));
            upd(l - max(0LL, d));
        }

        return {hi, lo};
    };

    auto [h, l] = dfs(dfs, 1, 0);
    cout << h + l - a[1] << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(12);
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);

    int T = 1;
#ifdef MULTI_TEST
    cin >> T;
#endif
    while (T--) solve();
    return 0;
}