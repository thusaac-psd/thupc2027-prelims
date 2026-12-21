#include <bits/stdc++.h>
#define LL long long
using namespace std;
const int NR = 2e6 + 5;
const LL inf = 2e18;

int n, a[NR];
vector<int> e[NR];

void clear() {
    for (int i = 1; i <= n; i++) e[i].clear();
}

void upd(LL &mx1, LL &mx2, LL x) {
    if (x > mx1) mx2 = mx1, mx1 = x;
    else if (x > mx2) mx2 = x;
}

pair<LL, LL> dfs(int u, int fa) {
    LL mx1 = -inf, mx2 = -inf;
    for (auto v : e[u]) {
        if (v == fa) continue;
        auto [x, y] = dfs(v, u);
        upd(mx1, mx2, x), upd(mx1, mx2, y);
    }
    upd(mx1, mx2, max(0, -a[u]));
    upd(mx1, mx2, max(0, -a[u]));
    if (a[fa] > a[u]) return {mx2 - (a[fa] - a[u]), mx1};
    return {mx1 - (a[fa] - a[u]), mx2};
}

void work() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        e[u].push_back(v), e[v].push_back(u);
    }
    auto [x, y] = dfs(1, 0);
    cout << max(0ll, x) + max(0ll, y) << '\n';
}

int main() {
    // freopen("H1.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    int T; cin >> T;
    while (T--) work(), clear();
    cerr << (double)clock() / CLOCKS_PER_SEC << endl;
    return 0;
}