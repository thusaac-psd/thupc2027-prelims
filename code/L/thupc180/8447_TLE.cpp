#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2005, P = 1e9 + 7;
int T, n, k, a[N], dep[N], vis[N], pw[N];
vector<int> G[N];
void dfs(int u, int fa) {
    if (!fa) dep[u] = 0;
    else dep[u] = dep[fa] + 1;
    for (int v : G[u]) if (v ^ fa) {
        dfs(v, u);
    }
}
int ans = 0;
void dfs1(int u, int fa, int val) {
    for (int v : G[u]) if (v ^ fa) {
        if (!vis[v]) dfs1(v, u, val);
        else ans = (ans + val) % P, dfs1(v, u, val * 2 % P);
    }
}
vector<int> lnk;
map<int, int> subtree[N];
int num[N];
void dfs2(int u, int fa) {
    lnk.push_back(u);
    if (vis[u] && dep[u] >= -k / 2) {
        num[lnk[dep[u] + k / 2]]++;
        subtree[lnk[dep[u] + k / 2]][lnk[dep[u] + k / 2 + 1]]++;
    }
    for (int v : G[u]) if (v ^ fa) dfs2(v, u);
    lnk.pop_back();
}
int inv[N];
void dfs3(int u, int fa, int mul) {
    int tmp = 1;
    for (auto [x, y] : subtree[u]) tmp = tmp * (y + 1) % P;
    ans = (ans + mul * (tmp - 1)) % P;
    for (int v : G[u]) if (v ^ fa) 
        dfs3(v, u, mul * tmp % P * inv[1 + subtree[u][v]] % P);
}
void solve(int tid) {
    cin >> n >> k;
    pw[0] = 1, inv[1] = 1;
    for (int i = 1; i <= n; i++) G[i] = {}, pw[i] = pw[i - 1] * 2 % P;
    for (int i = 2; i <= n; i++) inv[i] = (P - P / i) * inv[P % i] % P;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    ans = 0;
    for (int i = 1; i <= n; i++) {
        dfs(i, 0);
        vector<int> valid;
        vis[i] = 1;
        for (int j = 1; j <= n; j++) {
            vis[j] = 0;
            if (a[i] < a[j] || (a[i] == a[j] && i < j)) {
                if (a[j] - a[i] == dep[j] + k) {
                    valid.push_back(j);
                    vis[j] = 1;
                } 
            }
        }
        if (k % 2 == 0 && k <= 0) {
            if (k == 0) {
                ans = (ans + 1) % P;
                dfs1(i, 0, 1);
            } else {
                for (int j = 1; j <= n; j++) subtree[j].clear(), num[j] = 0;
                dfs2(i, 0), dfs3(i, 0, 1);
                ans = (ans + 1) % P;
            }
        } else ans = (ans + 1 + valid.size()) % P;
    }
    cout << ans << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(false);
    cin >> T;
    for (int i = 1; i <= T; i++) solve(i);
    return 0;
}