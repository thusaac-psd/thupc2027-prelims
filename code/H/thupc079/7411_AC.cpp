#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e6 + 5;
const int INF = 2e18; 
vector <int> p[N];
int a[N], f[N][3][3], g[3][3];
inline void chmax(int &x, int y) { if (x < y) x = y; }
void dfs(int k, int fa) {
    memset(f[k], -0x3f, sizeof(f[k]));
    f[k][1][1] = 0, f[k][2][2] = a[k], f[k][0][0] = -a[k];
    for (auto i : p[k]) {
        if (i == fa) continue; dfs(i, k);
        memcpy(g, f[k], sizeof(g)), memset(f[k], -0x3f, sizeof(f[k]));
        for (int x = -1; x <= 1; x++)
            for (int y = -1; y <= x; y++)
                for (int p = -1; p <= 1; p++)    
                    for (int q = -1; q <= p; q++) 
                        if (p + x < 2 && y + q > -2) 
                            chmax(f[k][x + max(p, 0ll) + 1][y + min(q, 0ll) + 1], 
                                    g[x + 1][y + 1] + f[i][p + 1][q + 1]);                      
    }
}
inline void solve() {
    int n; cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i], p[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        p[u].push_back(v), p[v].push_back(u);
    }
    dfs(1, 0); int ans = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j <= i; j++) chmax(ans, f[1][i][j]);
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}