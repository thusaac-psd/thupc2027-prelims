#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ll long long
#define V vector

ll mine(ll a, ll b, ll c) {
    return min(min(a, b), c);
}

void solve() {
    int n, maxi = 0, maxj = 0; ll A = 0; cin >> n;
    V < ll > a(n + 1);
    V < int > cnt2(n + 1), cnt3(n + 1);
    V < V < V < int > > > vec(70, V < V < int > > (40, V < int > (0)));

    for (int i = 1; i <= n; ++ i)
        cin >> a[i], A += a[i];

    while (A % 2 == 0) maxi ++, A /= 2;
    while (A % 3 == 0) maxj ++, A /= 3;
    
    for (int i = 1; i <= n; ++ i) {
        ll x = a[i];
        while (x % 2 == 0) {
            cnt2[i] ++;
            x /= 2;
        }
        while (x % 3 == 0) {
            cnt3[i] ++;
            x /= 3;
        }
        vec[cnt2[i]][cnt3[i]].push_back(i);

        if (x != A) { cout << "No\n"; return; }
    }
    V < V < int > > ans;
    for (int i = 0; i < maxi; ++ i) {
        ll need = 0;
        for (int j = maxj; j >= 0; -- j) {
            need *= 3;
            while (need && vec[i][j].size() >= 3) {
                int z = vec[i][j].back(); vec[i][j].pop_back();
                int y = vec[i][j].back(); vec[i][j].pop_back();
                int x = vec[i][j].back(); vec[i][j].pop_back();
                // cout << x << ' ' << y << ' ' << z << '\n';
                ans.push_back({x, y, z}); need -= 3;
                vec[i][j + 1].push_back(mine(x, y, z));
            }
            while (! need && vec[i][j].size() >= 2) {
                int y = vec[i][j].back(); vec[i][j].pop_back();
                int x = vec[i][j].back(); vec[i][j].pop_back();
                ans.push_back({x, y});
                // cout << x << ' ' << y << '\n';
                vec[i + 1][j].push_back(min(x, y));
            }
            if (! need && vec[i][j].size()) need ++;
            else need -= vec[i][j].size();
        }
        if (need) { cout << "No\n"; return; }
        for (int j = 0; j <= maxj; ++ j) {
            while (vec[i][j].size() >= 3) {
                int z = vec[i][j].back(); vec[i][j].pop_back();
                int y = vec[i][j].back(); vec[i][j].pop_back();
                int x = vec[i][j].back(); vec[i][j].pop_back();
                // cout << x << ' ' << y << ' ' << z << '\n';
                ans.push_back({x, y, z});
                vec[i][j + 1].push_back(mine(x, y, z));
            }
            while (vec[i][j].size() >= 2) {
                int y = vec[i][j].back(); vec[i][j].pop_back();
                int x = vec[i][j].back(); vec[i][j].pop_back();
                // cout << x << ' ' << y << '\n';
                ans.push_back({x, y});
                vec[i + 1][j].push_back(min(x, y));
            }
        }
    }
    int cnt = 0;
    for (int j = 0; j <= maxj; ++ j) {
        while (vec[maxi][j].size() >= 3) {
            int z = vec[maxi][j].back(); vec[maxi][j].pop_back();
            int y = vec[maxi][j].back(); vec[maxi][j].pop_back();
            int x = vec[maxi][j].back(); vec[maxi][j].pop_back();
            // cout << x << ' ' << y << ' ' << z << '\n';
            ans.push_back({x, y, z});
            vec[maxi][j + 1].push_back(mine(x, y, z));
        }
        if (vec[maxi][j].size() > 1) {
            cout << "No\n";
            return;
        }
        if (vec[maxi][j].size() == 1) cnt ++;
    }
    if (cnt > 1) { cout << "No\n"; return; }
    cout << "Yes\n";
    cout << ans.size() << '\n';
    for (auto x : ans) {
        cout << x.size() << ' ';
        for (auto y : x) cout << y << ' ';
        cout << '\n';
    }

}

signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    int t; cin >> t;
    while (t --) solve();
    return 0;
}