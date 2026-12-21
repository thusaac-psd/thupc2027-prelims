#include <bits/extc++.h>

using namespace std;

#define ll long long

const int N = 2000005;
mt19937 ci(time(0));

int n, k;
vector<int> e[N];
ll val[N];
ll a[N], l[N], r[N];

void dfs(int u, int fa) {
    vector<int> buf;
    for (auto v : e[u]) if (v != fa) {
        dfs(v, u);
        buf.push_back(v);
    }
    
    vector<int> tmp;
    ll mn = 1e18;
    int T = 100000;
    while (T--) {
        shuffle(buf.begin(), buf.end(), ci);
        l[u] = r[u] = a[u];
        val[u] = 0;
        for (auto v : buf) {
            if (max(l[u], l[v]) <= min(r[u], r[v])) {
                val[u] += val[v];
                l[u] = max(l[u], l[v]);
                r[u] = min(r[u], r[v]);
            } else if (l[u] < l[v]) {
                val[u] += val[v] + l[v] - r[u];
                l[u] = r[u];
                r[u] = l[v];
            } else {
                val[u] += val[v] + l[u] - r[v];
                r[u] = l[u];
                l[u] = r[v];
            }
        }
        if (val[u] < mn) {
            tmp = buf;
            mn = val[u];
        }
    }
    buf = tmp;
    l[u] = r[u] = a[u];
    val[u] = 0;
    for (auto v : buf) {
        if (max(l[u], l[v]) <= min(r[u], r[v])) {
            val[u] += val[v];
            l[u] = max(l[u], l[v]);
            r[u] = min(r[u], r[v]);
        } else if (l[u] < l[v]) {
            val[u] += val[v] + l[v] - r[u];
            l[u] = r[u];
            r[u] = l[v];
        } else {
            val[u] += val[v] + l[u] - r[v];
            r[u] = l[u];
            l[u] = r[v];
        }
    }
    // cerr << u << " " << l[u] << " " << r[u] << " " << val[u] << "\n";
}

void work() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        e[i].clear();
    }
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        e[a].push_back(b);
        e[b].push_back(a);
    }
    dfs(1, 0);
    ll ans = 0;
    if (0 < l[1]) {
        ans = l[1] + val[1];
    } else if (0 > r[1]) {
        ans = -r[1] + val[1];
    } else {
        ans = val[1];
    }
    cout << ans << "\n";
    // exit(0);
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        work();
    }
    return 0;
}