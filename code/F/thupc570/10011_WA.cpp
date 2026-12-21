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
    set<pair<i64, int>> st;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        st.emplace(a[i], i);
    }

    vector<vector<i64>> res;
    while (st.size() > 1) {
        auto [v, idx] = *st.begin();
        vector<pair<i64, int>> b;
        while (!st.empty() && st.begin()->first == v) {
            b.emplace_back(*st.begin());
            st.erase(st.begin());
        }
        if (b.size() == 1) {
            cout << "No\n";
            return;
        }
        int i = 0;
        if (b.size() & 1) {
            res.push_back({b[i].second, b[i + 1].second, b[i + 2].second});
            st.emplace(v * 3, b[i].second);
            i += 3;
        }
        for (; i < b.size(); i += 2) {
            res.push_back({b[i].second, b[i + 1].second});
            st.emplace(v * 2, b[i].second);
        }
    }
    cout << "Yes\n";
    cout << res.size() << "\n";
    for (auto &v: res) {
        cout << v.size();
        for (auto &e: v) {
            cout << " " << e + 1;
        }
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
