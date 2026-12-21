#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Maxn = 2e6 + 5;
vector<int> edge[Maxn];
ll ans1 = 0, ans2 = 0, mx = 0, mi = 0, a[Maxn], f[Maxn], g[Maxn], b[Maxn];
void adde(int x, int y) {
    edge[x].push_back(y);
    edge[y].push_back(x);
}
void dfs(int x, int fa) {
    f[x] = max(0ll, a[x]);
    for (auto &y : edge[x]) {
        if (y == fa) continue;
        dfs(y, x);
        f[x] = max(f[x], f[y]);
    }
    a[x] -= f[x];
    // cout << x << " " << a[x] << " " << f[x] << " !\n";
}
void dfs2(int x, int fa) {
    for (auto &y : edge[x]) {
        if (y == fa) continue;
        ans1 += max(a[x], a[y]);
        dfs2(y, x);
    }
}

void dfs3(int x, int fa) {
    g[x] = min(0ll, b[x]);
    for (auto &y : edge[x]) {
        if (y == fa) continue;
        dfs3(y, x);
        g[x] = min(g[x], g[y]);
    }
    b[x] -= g[x];
    // cout << x << " " << b[x] << " " << g[x] << " !\n";
}
void dfs4(int x, int fa) {
    for (auto &y : edge[x]) {
        if (y == fa) continue;
        ans2 -= min(b[x], b[y]);
        dfs4(y, x);
    }
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) b[i] = a[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        adde(x, y);
    }
    int z = 0, zz = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] > mx) {
            mx = a[i];
            z = i;
        }
        if (b[i] < mi) {
            mi = b[i];
            zz = i;
        }
    }
    if (z) dfs(z, 0);
    if (zz) dfs3(zz, 0);
    ans1 += mx;
    ans2 -= mi;
    for (int i = 1; i <= n; i++) ans1 -= a[i];
    for (int i = 1; i <= n; i++) ans2 += b[i];
    dfs2(1, 0);
    dfs4(1, 0);
    cout << min(ans1, ans2) << "\n";
    for (int i = 1; i <= n; i++) {
        a[i] = f[i] = 0;
        b[i] = g[i] = 0;
        edge[i] = vector<int>();
    }
    ans1 = ans2 = mx = 0;
}
int main() {
    cin.tie(0)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}