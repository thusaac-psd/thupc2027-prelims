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

auto factor(ll n) {
    int x = 0, y = 0;
    while (n % 2 == 0) n /= 2, ++x;
    while (n % 3 == 0) n /= 3, ++y;
    return tuple{n, x, y};
}

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    ll s = 0;
    for (int i = 1; i <= n; ++i) s += a[i];
    auto [K, X, Y] = factor(s);

    vector<array<int, 3>> p;
    for (int i = 1; i <= n; ++i) {
        auto [k, x, y] = factor(a[i]);
        if (k != K || x > X || y > Y) {
            // debug(i, k, x, y, K, X, Y);
            cout << "No\n";
            return;
        }
        p.push_back({y, x, i});
    }
    sort(p.rbegin(), p.rend());

    //===============================

    vector<vector<pii>> g(X + 1);
    vector<int> b(2 * n + 2);
    vector<array<int, 3>> re;

    g[X].push_back({Y, 1});
    int tot = 1;

    for (auto [y, x, idx] : p) {
        int i = x;
        while (i <= X && g[i].empty()) ++i;
        if (i > X) {
            // debug(i, X);
            cout << "No\n";
            return;
        }

        auto [j, u] = g[i].back();
        g[i].pop_back();

        while (j > y || i > x) {
            int t;

            if (j > y)
                t = 3, j--;
            else
                t = 2, i--;

            if (tot + t >= 2 * n) {
                cout << "No\n";
                return;
            }

            re.push_back({u, tot + 1, t});
            u = ++tot;

            for (int k = 1; k < t; ++k) g[i].push_back({j, ++tot});
        }
        b[u] = idx;
    }

    cout << "Yes\n";
    cout << re.size() << "\n";
    reverse(re.begin(), re.end());

    for (auto [u, v, t] : re) {
        cout << t;
        vector<int> ans;
        for (int k = 0; k < t; ++k) ans.push_back(b[v + k]);
        sort(ans.begin(), ans.end());
        for (int r : ans) cout << " " << r;
        cout << "\n";

        b[u] = ans[0];
    }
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