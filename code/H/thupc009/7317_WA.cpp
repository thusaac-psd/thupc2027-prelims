#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Maxn = 2e6 + 5;
vector<int> edge[Maxn];
ll ans = 0, mx = 0, a[Maxn], f[Maxn];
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
        ans += max(a[x], a[y]);
        dfs2(y, x);
    }
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        adde(x, y);
    }
    int z = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] > mx) {
            mx = a[i];
            z = i;
        }
    }
    if (z) dfs(z, 0);
    ans += mx;
    for (int i = 1; i <= n; i++) ans -= a[i];
    dfs2(1, 0);
    cout << ans << "\n";
    for (int i = 1; i <= n; i++) {
        a[i] = f[i] = 0;
        edge[i] = vector<int>();
    }
    ans = mx = 0;
}
int main() {
    cin.tie(0)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}