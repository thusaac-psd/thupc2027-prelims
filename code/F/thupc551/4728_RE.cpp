#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector vec(61, vector(41, vector<int>()));
    vector<ll> base;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        int a = 0, b = 0;
        while (x % 2 == 0)
            a++, x /= 2;
        while (x % 3 == 0)
            b++, x /= 3;
        base.push_back(x);
        vec[a][b].push_back(i);
    }
    sort(base.begin(), base.end());
    if (base.front() != base.back()) {
        cout << "NO\n";
        return;
    }
    vector<vector<int>> ans;
    bool win = 1;
    function<int(int, int, ll)> dfs;
    dfs = [&](int x, int y, ll need) {
        if (!need)
            return 1;
        if (x < 0)
            return 0;
        if (vec[x][y].size() >= need) {
            return 1;
        }
        if (dfs(x - 1, y, 2 * (need - vec[x][y].size()))) {
            ll cnt = need - vec[x - 1][y].size();
            for (int i = 0; i < cnt; i++) {
                int u = vec[x - 1][y].back();
                vec[x - 1][y].pop_back();
                int v = vec[x - 1][y].back();
                vec[x - 1][y].pop_back();
                vec[x][y].push_back(min(u, v));
                ans.push_back({u, v});
            }
            return 1;
        }
        return 0;
    };
    for (int j = 0; j <= 40; j++) {
        int now = 0, end = 0;
        for (int i = 0; i <= 60; i++) {
            now += vec[i][j].size();
            if (now % 2) {
                end = i;
                break;
            }
            now /= 2;
        }
        if (now == 1) {
            int bad = 0;
            for (int p = j; p <= 40; p++)
                for (int i = (p == j ? end + 1 : 0); i <= 60; i++)
                    if (vec[i][p].size())
                        bad = 1;
            if (!bad) {
                dfs(end, j, 1);
                win = 1;
                break;
            }
        }
        for (int i = 60; i >= 0; i--) {
            ll need = 3 - vec[i][j].size() % 3;
            if (need == 3)
                need = 0;
            if (need) {
                bool ok = dfs(i, j, need + vec[i][j].size());
                if (!ok) {
                    cout << "NO\n";
                    return;
                }
            }
            while (vec[i][j].size()) {
                int x = vec[i][j].back();
                vec[i][j].pop_back();
                int y = vec[i][j].back();
                vec[i][j].pop_back();
                int z = vec[i][j].back();
                vec[i][j].pop_back();
                vec[i][j + 1].push_back(min({x, y, z}));
                ans.push_back({x, y, z});
            }
        }
    }
    cout << "YES\n";
    cout << ans.size() << "\n";
    for (auto v : ans) {
        sort(v.begin(), v.end());
        cout << v.size() << " ";
        for (int i = 0; i < v.size(); i++)
            cout << v[i] + 1 << " \n"[i + 1 == v.size()];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
}