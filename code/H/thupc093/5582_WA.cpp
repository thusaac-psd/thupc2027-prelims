#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        vector<vector<int>> adj(n + 1);
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        if (n == 1) {
            cout << llabs(a[1]) << '\n';
            continue;
        }
        vector<int> parent(n + 1, 0), order;
        order.reserve(n);
        vector<int> st;
        st.push_back(1);
        parent[1] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                st.push_back(v);
            }
        }
        vector<ll> b(n + 1, 0);
        ll ans = 0;
        for (int idx = n - 1; idx >= 0; --idx) {
            int u = order[idx];
            ll L = 0, R = 0;
            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                if (b[v] > 0) {
                    L -= b[v];
                } else if (b[v] < 0) {
                    R -= b[v]; // b[v] < 0，故 R 增加
                }
            }
            if (a[u] + L > 0) {
                b[u] = a[u] + L;
            } else if (a[u] + R < 0) {
                b[u] = a[u] + R;
            } else {
                b[u] = 0;
            }
            ans += llabs(b[u]);
        }
        cout << ans << '\n';
    }
    return 0;
}