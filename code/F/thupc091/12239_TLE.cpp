#include<bits/stdc++.h>
using namespace std;
#define ll long long
void solve()
{
    int n;
    cin >> n;
    vector<ll> a(n), v;
    int tot=0;
    
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        // v.emplace_back(a[i]);
        ll tp = a[i];
        while (1 + 1 == 2) {
            ll ttp = tp;
            while (1 + 1 == 2) {
                // v.emplace_back(ttp);
                tot++;
                if (ttp <= 3000000000000000000 / 3) {
                    ttp *= 3;
                } else {
                    break;
                }
            }
            if (tp <= 3000000000000000000 / 2) {
                tp *= 2;
            } else {
                break;
            }
        }
    }

    v.reserve(tot);
    
    for (int i = 0; i < n; ++i) {
        // cin >> a[i];
        // v.emplace_back(a[i]);
        int tp = a[i];
        while (1 + 1 == 2) {
            int ttp = tp;
            while (1 + 1 == 2) {
                v.emplace_back(ttp);
                if (ttp <= 3000000000000000000 / 3) {
                    ttp *= 3;
                } else {
                    break;
                }
            }
            if (tp <= 3000000000000000000 / 2) {
                tp *= 2;
            } else {
                break;
            }
        }
    }
        {
        unique_ptr<int[]> c0(new int[1100006]());
        for (auto i : v) c0[i & ((1 << 20) - 1)]++;
        for (int i = 1; i <= 1100000; i++) c0[i] += c0[i - 1];
        vector<ll> tp(v.size());
        for (int i = (int)v.size() - 1; i >= 0; i--) tp[--c0[v[i] & ((1 << 20) - 1)]] = v[i];
        v.swap(tp);
    }
    {
        unique_ptr<int[]> c0(new int[1100006]());
        for (auto i : v) c0[(i >> 20) & ((1 << 20) - 1)]++;
        for (int i = 1; i <= 1100000; i++) c0[i] += c0[i - 1];
        vector<ll> tp(v.size());
        for (int i = (int)v.size() - 1; i >= 0; i--) tp[--c0[(v[i] >> 20) & ((1 << 20) - 1)]] = v[i];
        v.swap(tp);
    }
    {
        unique_ptr<int[]> c0(new int[3000006]());
        for (auto i : v) c0[i >> 40]++;
        for (int i = 1; i <= 3000000; i++) c0[i] += c0[i - 1];
        vector<ll> tp(v.size());
        for (int i = (int)v.size() - 1; i >= 0; i--) tp[--c0[v[i] >> 40]] = v[i];
        v.swap(tp);
    }
    v.erase(unique(v.begin(), v.end()), v.end());
    auto idx = [&](int x) -> int {
        return lower_bound(v.begin(), v.end(), x) - v.begin();
    };
    vector<priority_queue<int, vector<int>, greater<int>>> pos(v.size());
    for (int i = 0; i < n; ++i) {
        // cout << idx(a[i]) << ' ';
        pos[idx(a[i])].push(i);
    }
    // cout << '\n';
    vector<vector<int>> ans;
    int cnt = 0;
    for (int i = 0; i < v.size(); ++i) {
        if (pos[i].size() == 0) {
            continue;
        }
        if (pos[i].size() == 1 && cnt != n - 1) {
            // cout << i << ' ';
            cout << "No\n";
            return;
        }
        if (cnt == n - 1) {
            break;
        }
        // cout << v[i] << ' ' << pos[i].size() << '\n';
        // pos[i].size() >= 2
        int nx = idx(v[i] * 3);
        if (pos[nx].size() != 0 && pos[nx].size() <= 2 || (pos[i].size() & 1)) {
            if (pos[i].size() < 3) {
                // cout << v[i] << ' ';
                cout << "No\n";
                // cout << pos[i].size() << '\n';
                // for (int j = 0; j < ans.size(); j++) {
                //     cout << ans[j].size() << ' ';
                //     for (int k = 0; k < ans[j].size(); k++) {
                //         cout << ans[j][k] << ' ';
                //     }
                //     cout << '\n';
                // }
                return;
            } else {
                vector<int> tp;
                tp.emplace_back(pos[i].top());
                pos[nx].push(pos[i].top());
                pos[i].pop();
                tp.emplace_back(pos[i].top());
                pos[i].pop();
                tp.emplace_back(pos[i].top());
                pos[i].pop();
                // cout << "ihfksjdnfjkhdfjksadfdj" << '\n';
                // cout << nx << ' ' << v[i] * 3 << '\n';
                ans.emplace_back(tp);
                cnt += 2;
            }
        }
        nx = idx(v[i] * 2);
        while (pos[i].size()) {
            vector<int> tp;
            tp.emplace_back(pos[i].top());
            pos[nx].push(pos[i].top());
            pos[i].pop();
            tp.emplace_back(pos[i].top());
            pos[i].pop();
            ans.emplace_back(tp);
            cnt++;
        }
    }
    cout << "Yes" << '\n';
    cout << ans.size() << '\n';
    for (int i = 0; i < ans.size(); ++i) {
        cout << ans[i].size() << ' ';
        for (int j = 0; j < ans[i].size(); ++j) {
            cout << ans[i][j] + 1 << ' ';
        }
        cout << '\n';
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}