#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll inf = -1e14;

int n;
vector<vector<int>> e;
vector<int> a;


array<ll, 9> dfs(int u, int fa) {
    ll tmp[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            tmp[i][j] = inf;

    tmp[0][2] = 0;

    for (int v : e[u]) {
        if (v == fa) continue;

        auto d = dfs(v, u);

        ll ntmp[3][3];

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                ntmp[i][j] = inf;

        for (int sp = 0; sp < 3; sp++)
            for (int sn = 0; sn < 3; sn++) {
                if (tmp[sp][sn] <= inf / 2) continue;

                for (int ma = -1; ma <= 1; ma++)
                    for (int mi = -1; mi <= 1; mi++) {
                        if (mi > ma) continue;
                        ll w = d[(ma + 1) * 3 + (mi + 1)];
                        if (w <= inf / 2) continue;

                        int np = sp + max(0, ma), ns = sn + min(0, mi);

                        if (np > 2 || ns < 0) continue;

                        ntmp[np][ns] = max(ntmp[np][ns], tmp[sp][sn] + w);
                    }
            }

        memcpy(tmp, ntmp, sizeof(tmp));
    }

    array<ll, 9> d;
    for (int i = 0; i < 9; i++) d[i] = inf;
    
    for (int y = -1; y <= 1; y++) {
        for (int sp = 0; sp <= 2; sp++)
            for (int sn = 0; sn <= 2; sn++) {
                if (tmp[sp][sn] <= inf / 2) continue;
                
                int ma = sp + y, mi = sn + y - 2;
                if (ma < mi || mi < -1 || ma > 1) continue;
                int id = (ma + 1) * 3 + (mi + 1);

                d[id] = max(d[id], tmp[sp][sn] - (ll)a[u] * y);
            }
    }

    return d;
}

int main () {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

    int T; cin >> T;

    while (T--) {
        cin >> n;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];

        e.assign(n + 1, {});
        for (int i = 1; i < n; i++) {
            int u, v; cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        auto d = dfs(1, 0);

        ll ans = inf;

        for (ll x : d) ans = max(ans, x);
        cout << ans << '\n';
    }
	return 0;
}
