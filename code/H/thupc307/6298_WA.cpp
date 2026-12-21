#include<bits/stdc++.h>
using namespace std;

void update(pair<long long, long long>& pr, long long t) {
    if(pr.first < t) pr.second = pr.first, pr.first = t;
    else if(pr.second < t) pr.second = t;
}

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    vector<vector<int>> g(n + 1);
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }

    long long ans = 0;

    function<pair<long long, long long>(int, int)> dfs = [&](int u, int pre) {
        pair<long long, long long> inc = {0, 0}, dec = {0, 0};
        for(auto v: g[u]) if(v != pre) {
            auto t = dfs(v, u);
            update(inc, t.first);
            update(dec, t.second);
        }

        pair<long long, long long> res = {inc.second, dec.second};
        long long tar = a[u] - (res.first - res.second);

        if(tar > 0) res.first += tar;
        else res.second += (-tar);

        long long x = inc.first - inc.second, y = dec.first - dec.second;
        if(tar > 0) x -= min(x, tar);
        if(tar < 0) y -= min(y, -tar);
        ans += x;
        ans += y;

        return res;
    };

    auto res = dfs(1, 0);
    ans += res.first + res.second;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    while(tt--) {
        solve();
    }
    return 0;
}