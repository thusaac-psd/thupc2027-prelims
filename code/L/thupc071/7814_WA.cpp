#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1e9 + 7;
const int N = 1e4 + 100;
int n, k, f[22][N], dep[N], a[N];
vector<int> e[N];
ll ans = 0;

void dfs(int u, int fa) {
    f[0][u] = fa;
    dep[u] = dep[fa] + 1;
    for (int i = 0; i < e[u].size(); i++) {
        int v = e[u][i];
        if (v == fa)
            continue;
        dfs(v, u);
    }
}

ll fastpow(int a, int p) {
    ll ans = 1, now = a;
    while (p >= 1) {
        if (p % 2)
            (ans *= now) %= MOD;
        (now *= now) %= MOD;
        p /= 2;
    }
    return ans;
}

int lca(int a, int b) {
    if (dep[a] > dep[b]) {
        swap(a, b);
    }
    int del = dep[b] - dep[a];
    for (int i = 20; i >= 0; i--) {
        if (del & (1 << i)) {
            b = f[i][b];
        }
    }
    if (a == b)
        return a;
    for (int i = 20; i >= 0; i--) {
        if (f[i][a] != f[i][b]) {
            a = f[i][a];
            b = f[i][b];
        }
    }
    return f[0][a];
}

int dist(int a, int b) {
    int lc = lca(a, b);
    return dep[a] + dep[b] - 2 * dep[lc];
}

struct DSU {
    int f[N];
    void init(int n) {
        for (int i = 1; i <= n; i++) {
            f[i] = i;
        }
    }
    int find(int x) {
        if (f[x] == x)
            return x;
        f[x] = find(f[x]);
        return f[x];
    }
    void merge(int a, int b) {
        a = find(a), b = find(b);
        f[a] = b;
    }
    int query(int a, int b) { return find(a) == find(b); }
} dsu;

void solve() {
    cin >> n >> k;
    dsu.init(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    for (int i = 1; i <= 20; i++) {
        for (int j = 1; j <= n; j++) {
            f[i][j] = f[i - 1][f[i - 1][j]];
        }
    }
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (abs(a[i] - a[j]) == dist(i, j) + k) {
                dsu.merge(i, j);
            }
        }
    }
    unordered_map<int, int> ump;
    for (int i = 1; i <= n; i++) {
        ump[dsu.f[i]]++;
    }
    for (auto i : ump) {
        int cnt = i.second;
        (ans += fastpow(2, 3) - 1) %= MOD;
    }
    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}