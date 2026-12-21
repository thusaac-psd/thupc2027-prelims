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
        ll base = 0;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            base += llabs(a[i]);
        }

        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
            if (a[u] != 0 && a[v] != 0 && (a[u] > 0) == (a[v] > 0)) {
                base -= min(llabs(a[u]), llabs(a[v]));
            }
        }
        vector<int> comp(n + 1, -1);
        vector<ll> max_abs;
        int comp_cnt = 0;

        for (int i = 1; i <= n; i++) {
            if (a[i] != 0 && comp[i] == -1) {
                stack<int> st;
                st.push(i);
                comp[i] = comp_cnt;
                ll mx = llabs(a[i]);

                while (!st.empty()) {
                    int u = st.top();
                    st.pop();
                    for (int v : adj[u]) {
                        if (a[v] != 0 && (a[u] > 0) == (a[v] > 0) && comp[v] == -1) {
                            comp[v] = comp_cnt;
                            mx = max(mx, llabs(a[v]));
                            st.push(v);
                        }
                    }
                }

                max_abs.push_back(mx);
                comp_cnt++;
            }
        }
        vector<int> zero_comp(n + 1, -1);
        int zero_cnt = 0;

        for (int i = 1; i <= n; i++) {
            if (a[i] == 0 && zero_comp[i] == -1) {
                stack<int> st;
                st.push(i);
                zero_comp[i] = zero_cnt;

                while (!st.empty()) {
                    int u = st.top();
                    st.pop();
                    for (int v : adj[u]) {
                        if (a[v] == 0 && zero_comp[v] == -1) {
                            zero_comp[v] = zero_cnt;
                            st.push(v);
                        }
                    }
                }

                zero_cnt++;
            }
        }
        vector<vector<ll>> zero_heights(zero_cnt);

        for (int u = 1; u <= n; u++) {
            if (a[u] == 0) {
                int zid = zero_comp[u];
                for (int v : adj[u]) {
                    if (a[v] != 0) {
                        int cid = comp[v];
                        zero_heights[zid].push_back(max_abs[cid]);
                    }
                }
            }
        }
        for (int z = 0; z < zero_cnt; z++) {
            auto &vec = zero_heights[z];
            ll sum = 0;
            ll mx1 = 0, mx2 = 0;

            for (ll h : vec) {
                sum += h;
                if (h >= mx1) {
                    mx2 = mx1;
                    mx1 = h;
                } else if (h > mx2) {
                    mx2 = h;
                }
            }
            base -= (sum - mx1 - mx2);
        }

        cout << base << '\n';
    }

    return 0;
}