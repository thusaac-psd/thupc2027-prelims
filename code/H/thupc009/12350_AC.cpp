#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Maxn = 2e6 + 5;
vector<int> edge[Maxn];
ll ans = 0, mx = 0, a[Maxn], f[Maxn], g[Maxn];
void adde(int x, int y) {
    edge[x].push_back(y);
    edge[y].push_back(x);
}
void dfs(int x, int fa) {
    f[x] = abs(a[x]);
    ll mx = 0, mx2 = 0;
    for (auto &y : edge[x]) {
        if (y == fa) continue;
        dfs(y, x);
        ll z = f[y] + abs(a[x] - a[y]);
        f[x] = max(f[x], z);
        if (z > mx) {
            mx2 = mx;
            mx = z;
        }
        else if (z > mx2) mx2 = z;
    }
    ans = max(ans, max(f[x] + abs(a[x]), mx + mx2));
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
    dfs(1, 0);
    cout << ans / 2 << "\n";
    for (int i = 1; i <= n; i++) {
        a[i] = f[i] = g[i] = 0;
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