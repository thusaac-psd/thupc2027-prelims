//#undef YJL
#include <bits/stdc++.h>
//#include <atcoder/all>

#ifdef YJL

#include <algo/debug.h>

#else
#define debug(...)0
#define debugN(...)0
#endif
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    i64 s = 0;
    set<pair<i64, int>> st;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        s += a[i];
        st.emplace(a[i], i);
    }
    auto b = a;
    std::sort(b.rbegin(), b.rend());

    map<i64, int> freq;
    freq[s] = 1;
    vector<tuple<i64, i64, i64>> ans;
    for (auto &e: b) {
        bool ac = false;
        for (i64 i = 1; !ac && e * i <= freq.rbegin()->first; i *= 2) {
            for (i64 j = 1; !ac && e * i * j <= freq.rbegin()->first; j *= 3) {
                auto it = freq.find(e * i * j);
                if (it != freq.end()) {
                    if (--it->second == 0) {
                        freq.erase(it);
                    }
                    if (i * j - 1) {
                        freq[e] += i * j - 1;
                        // i*j个 e-> i*j*e
                        ans.emplace_back(e, i, j);
                    }
                    ac = true;
                }
            }
        }
        if (!ac) {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
    std::reverse(ans.begin(), ans.end());

    vector<vector<i64>> res;
    for (auto [e, i, j]: ans) {
        // i*j个e -> j个e*i->e*i*j
        auto dfs = [&](auto &&df, i64 x, i64 y) -> void {
            if (x > 1) {
                for (int k = 0; k < 2; ++k) df(df, x / 2, y);
                i64 t = e * x * y / 2;
                res.push_back({t, t});
            } else if (y > 1) {
                for (int k = 0; k < 3; ++k) df(df, x, y / 3);
                i64 t = e * x * y / 3;
                res.push_back({t, t, t});
            }
        };
        dfs(dfs, i, j);
    }
    cout << res.size() << "\n";
    for (auto &v: res) {
        cout << v.size();
        int idx = n + 10;
        for (auto &e: v) {
            auto it = st.lower_bound({e, -1});
            cout << " " << it->second + 1;
            idx = min(idx, it->second);
            st.erase(it);
        }
        st.emplace(v[0] * v.size(), idx);
        cout << "\n";
    }
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
#ifdef YJLFILE
    freopen("1.in", "r", stdin);
#endif
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
