#include<bits/stdc++.h>
using namespace std;
#define IOS ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr)
using ll = long long;
using pii = pair<int, ll>;
#define fi first
#define se second
constexpr int MAXN = 2e6 + 5;
int n, a[MAXN];
vector<ll> dp[MAXN];
vector<int> G[MAXN];
void dfs(int u, int fa) {
    vector<ll>().swap(dp[u]);
    for (int v : G[u]) if (v != fa) {
        dfs(v, u);
        dp[u].emplace_back(dp[v][0] + max(0, a[v] - a[u]));
        dp[u].emplace_back(dp[v][1] + min(0, a[v] - a[u])); 
    }
    for (int t : {0, 1}) dp[u].emplace_back(max(0, -a[u]));
    sort(dp[u].rbegin(), dp[u].rend());
    dp[u].resize(2);
}
int main() {
    IOS;
    int T; cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) cin >> a[i], vector<int>().swap(G[i]);
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            G[u].emplace_back(v), G[v].emplace_back(u);
        }
        dfs(1, 0);
        cout << a[1] + dp[1][0] + dp[1][1] << '\n';
    }
    return 0;
}