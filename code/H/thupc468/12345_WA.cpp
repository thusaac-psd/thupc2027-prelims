#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(i,x,y) for(int i=x;i<=y;i++)
#ifdef ONLINE_JUDGE
#define debug(...) ((void)0)
#else
void err() { cerr << endl; }
template<typename T, typename... Args>
void err(T x, Args... y) {
    cerr << x << ' ';
    err(y...);
}
#define debug(y...) err(y)
#endif

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}


void solve() {
    int n;
    cin >> n;
    vector<int> b(n + 1);
    vector<vector<int>> go(n + 1);
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1, u, v; i <= n-1; i++) {
        cin >> u >> v;
        go[u].push_back(v);
        go[v].push_back(u);
    }

    using PII = pair<int, int>;

    auto calc = [&](int x) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = b[i] + x;
        vector<PII> dp(n + 1);
        auto dfs = [&](auto&& self, int u, int f) -> void {
            int cnt = 0;

            int max1 = -1, max11 = -1;
            int max2 = -1, max22 = -1;
            for (int to: go[u]) {
                if (to == f) continue;
                cnt++;
                self(self, to, u);
                if (dp[to].first > max1) {
                    max11 = max1;
                    max1 = dp[to].first;
                }
                else if (dp[to].first > max11) {
                    max11 = dp[to].first;
                }

                if (dp[to].second > max2) {
                    max22 = max2;
                    max2 = dp[to].second;
                }
                else if (dp[to].second > max22) {
                    max22 = dp[to].second;
                }
            }

            if (cnt == 0) {
                if (a[u] < 0) dp[u] = {-a[u], 0};
                else dp[u] = {0, a[u]};
                return;
            }
            
            
            if (cnt >= 2) {
                dp[u].first += max11;
                dp[u].second += max22;
                for (int to: go[u]) {
                    if (to == f) continue;
                    dp[to].first -= max11;
                    dp[to].second -= max22;
                    if (dp[to].first <= 0) dp[to].first = 0;
                    if (dp[to].second <= 0) dp[to].second = 0;
                }
            }
            
            int Add = -1, Sub = -1;
            for (int to: go[u]) {
                if (to == f) continue;
                for (int to: go[u]) {
                    if (to == f) continue;
                    if (dp[to].first > 0) {
                        Add = to;
                    }

                    if (dp[to].second > 0) {
                        Sub = to;
                    }
                }
            }
            

            if (a[u] + max11 - max22 <= 0) {
                // Add
                int dt = -(a[u] + max11 - max22);
                if (Add != -1) {
                    if (dt >= dp[Add].first) {
                        // dt -= dp[Add].first;
                        dp[Add].first = 0;
                    }
                    else {
                        dp[Add].first -= dt;
                        // dt = 0;
                    }
                }

                dp[u].first += dt;
            }
            else {
                // Sub
                int dt = a[u] + max11 - max22;
                if (Sub != -1) {
                    if (dt >= dp[Sub].second) {
                        // dt -= dp[Sub].second;
                        dp[Sub].second = 0;
                    }
                    else {
                        dp[Sub].second -= dt;
                        // dt = 0;
                    }
                }

                dp[u].second += dt;
            }

            if (Add != -1 && Sub != -1) {
                int x = min(dp[Add].first, dp[Sub].second);
                dp[Add].first -= x;
                dp[Sub].second -= x;
                dp[u].first += x;
                dp[u].second += x;
            }
        };

        dfs(dfs, 1, 0);
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += dp[i].first + dp[i].second;
        }
        return ans + abs(x);
    };

    int l = -2e10, r = 2e10;
    int ans = 1e18;
    while (r-l > 8) {
        int lm = l + (r - l) / 3;
        int rm = r - (r - l) / 3;
        if (calc(lm) <= calc(rm)) r = rm;
        else l = lm;
    }

    for (int i = l; i <= r; i++) ans = min(ans, calc(i));

    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) solve();
    return 0;
}