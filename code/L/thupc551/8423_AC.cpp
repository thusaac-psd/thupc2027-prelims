#include <bits/stdc++.h>
using namespace std;

constexpr int P = 1e9 + 7;

int qpow(int a, int b) {
    int ret = 1;
    while (b) {
        if (b & 1)
            ret = 1ll * ret * a % P;
        b >>= 1;
        a = 1ll * a * a % P;
    }
    return ret;
}

struct Prod {
    int prod, zero;

    Prod(int _p = 1, int _z = 0) : prod(_p), zero(_z) {}

    void add(int x, int v) {
        if (v == 0)
            zero++;
        else
            prod = 1ll * v * prod % P;
    }

    void del(int x, int v) {
        if (v == 0)
            zero--;
        else
            prod = 1ll * v * qpow(prod, P - 2) % P;
    }

    int val() {
        if (zero)
            return 0;
        return prod;
    }
};

void solve() {
    int n, k;   
    cin >> n >> k;
    vector g(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto rg = g;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    if (k > 0) {
        int ans = n;
        auto dfs = [&](auto self, int x, int fa, int d, int root) -> void {
            if (x < root && abs(a[x] - a[root]) == d + k) {
                ans++;
            }
            for (auto v : g[x]) {
                if (v == fa)
                    continue;
                self(self, v, x, d + 1, root);
            }
        };
        for (int i = 0; i < n; i++)
            dfs(dfs, i, -1, 0, i);
        cout << ans << "\n";
    } else if (k == 0) {
        int ans = n;
        vector<int> pw(n + 1);
        pw[0] = 1;
        for (int i = 1; i <= n; i++)
            pw[i] = pw[i - 1] * 2 % P;
        auto dfs = [&](auto self, int x, int fa, int d, int root, int cnt) -> void {
            if (a[x] - d == a[root]) {
                if (x != root)
                    ans = (ans + pw[cnt - 1]) % P;
                cnt++;
            }
            for (auto v : g[x]) {
                if (v == fa)
                    continue;
                self(self, v, x, d + 1, root, cnt);
            }
        };
        for (int i = 0; i < n; i++)
            dfs(dfs, i, -1, 0, i, 0);
        cout << ans << "\n";
    } else {
        k = abs(k);
        if (k % 2) {
            int ans = n;
            auto dfs = [&](auto self, int x, int fa, int d, int root) -> void {
                if (x < root && abs(a[x] - a[root]) == d - k) {
                    ans++;
                }
                for (auto v : g[x]) {
                    if (v == fa)
                        continue;
                    self(self, v, x, d + 1, root);
                }
            };
            for (int i = 0; i < n; i++)
                dfs(dfs, i, -1, 0, i);
            cout << ans << "\n";
            return;
        }
        k >>= 1;
        vector<int> to_chain(n), which(n);
        vector<int> st;
        auto dfs = [&](auto self, int x, int fa, int root) -> void {
            st.push_back(x);
            if (st.size() >= k + 1) {
                to_chain[x] = st[st.size() - 1 - k];
                which[x] = st[st.size() - k];
            }
            for (auto v : g[x]) {
                if (v == fa)
                    continue;
                self(self, v, x, root);
            }
            st.pop_back();
        };
        vector<int> f(n);
        vector<int> cnt(n);
        auto calc = [&](auto self, int x, int fa, int root, int d = 0) -> void {
            if (which[x] != -1) {
                if (a[x] > a[root] || (a[x] == a[root] && x > root)) {
                    if (a[x] - a[root] == d - k * 2)
                        cnt[which[x]]++;
                }
            }
            int end = 1;
            int go = 0;
            int pre = 1;
            for (auto v : g[x]) {
                if (v == fa)
                    continue;
                self(self, v, x, root, d + 1);
                end = 1ll * end * (1 + cnt[v]) % P;
                go = (1ll * go * (1 + cnt[v]) + 1ll * f[v] * pre) % P;
                pre = 1ll * pre * (1 + cnt[v]) % P;
            }
            f[x] = (end - 1 + P) % P;
            f[x] = (f[x] + go) % P;
        };
        int ans = n;
        for (int r = 0; r < n; r++) {
            to_chain = vector(n, -1);
            which = vector(n, -1);
            cnt = vector(n, 0);
            dfs(dfs, r, -1, 0);
            calc(calc, r, -1, r);
            ans = (ans + f[r]) % P;
        }
        cout << ans << "\n";
    }
}

int main() {
    
    // freopen("LL.in","r",stdin);
    // freopen("L.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
}