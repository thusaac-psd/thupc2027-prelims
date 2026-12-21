#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        vector<int> head(n + 1, -1);
        vector<int> to(2 * max(0, n - 1)), nxt(2 * max(0, n - 1));
        int ecnt = 0;
        auto add = [&](int u, int v) {
            to[ecnt] = v;
            nxt[ecnt] = head[u];
            head[u] = ecnt++;
        };

        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }

        if (n == 1) {
            cout << abs(a[1]) << '\n';
            continue;
        }

        // 迭代 DFS 得到先序与父节点
        vector<int> parent(n + 1, 0), order;
        order.reserve(n);
        vector<int> st;
        st.reserve(n);
        st.push_back(1);
        parent[1] = -1;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == parent[u]) continue;
                parent[v] = u;
                st.push_back(v);
            }
        }

        vector<ll> C(n + 1, 0);
        vector<ll> q1(n + 1, 0), q2(n + 1, 0);

        // 逆序处理（自底向上）
        for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
            int v = order[idx];
            ll cv = 0;
            ll vq1 = 0, vq2 = 0;

            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (parent[u] != v) continue; // 只处理子节点

                ll Au = max(a[u], 0LL), Nu = max(-a[u], 0LL);
                ll Av = max(a[v], 0LL), Nv = max(-a[v], 0LL);
                ll A = Au - Av;
                ll B = Nu - Nv;

                int k;
                ll S[6];
                int cnt = 0;

                if (q1[u] == 0) {
                    k = 2;
                    S[cnt++] = A;
                    S[cnt++] = B;
                } else if (q2[u] == 0) {
                    k = 1;
                    S[cnt++] = q1[u] + A;
                    S[cnt++] = q1[u] + B;
                    S[cnt++] = A;
                    S[cnt++] = B;
                } else {
                    k = 2;
                    S[cnt++] = q1[u] + A;
                    S[cnt++] = q1[u] + B;
                    S[cnt++] = q2[u] + A;
                    S[cnt++] = q2[u] + B;
                    S[cnt++] = A;
                    S[cnt++] = B;
                }

                sort(S, S + cnt, greater<ll>());
                int take = min(k, cnt);

                for (int i = 0; i < take; ++i) {
                    if (S[i] > 0) {
                        if (S[i] > vq1) {
                            vq2 = vq1;
                            vq1 = S[i];
                        } else if (S[i] > vq2) {
                            vq2 = S[i];
                        }
                    }
                }

                cv += C[u];
            }

            C[v] = cv;
            q1[v] = vq1;
            q2[v] = vq2;
        }

        // 根节点处理
        ll ans = C[1];
        ll A = max(a[1], 0LL), B = max(-a[1], 0LL);
        int k;
        ll S[6];
        int cnt = 0;

        if (q1[1] == 0) {
            k = 2;
            S[cnt++] = A;
            S[cnt++] = B;
        } else if (q2[1] == 0) {
            k = 1;
            S[cnt++] = q1[1] + A;
            S[cnt++] = q1[1] + B;
            S[cnt++] = A;
            S[cnt++] = B;
        } else {
            k = 2;
            S[cnt++] = q1[1] + A;
            S[cnt++] = q1[1] + B;
            S[cnt++] = q2[1] + A;
            S[cnt++] = q2[1] + B;
            S[cnt++] = A;
            S[cnt++] = B;
        }

        sort(S, S + cnt, greater<ll>());
        int take = min(k, cnt);
        for (int i = 0; i < take; ++i) {
            if (S[i] > 0) ans += S[i];
        }

        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}