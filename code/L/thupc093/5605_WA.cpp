#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 200005;

long long pow2v[MAXN];

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick() : n(0) {}
    Fenwick(int _n) { init(_n); }

    void init(int _n) {
        n = _n;
        bit.assign(n + 1, 0);
    }

    void add(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
            if (bit[idx] >= MOD) bit[idx] -= MOD;
        }
    }

    long long sumPrefix(int idx) const {
        long long res = 0;
        for (; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
            if (res >= MOD) res -= MOD;
        }
        return res;
    }

    long long queryRange(int l, int r) const {
        if (l > r) return 0;
        long long res = sumPrefix(r) - sumPrefix(l - 1);
        if (res < 0) res += MOD;
        return res;
    }
};

int n;
long long k;
vector<long long> a;
vector<vector<int>> g;

long long countPairs(long long kk) {
    long long res = 0;

    for (int src = 0; src < n; ++src) {
        vector<int> dist(n, -1);
        stack<int> st;
        dist[src] = 0;
        st.push(src);

        while (!st.empty()) {
            int u = st.top();
            st.pop();

            for (int v : g[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    st.push(v);
                }
            }
        }

        for (int j = src + 1; j < n; ++j) {
            long long rhs = (long long)dist[j] + kk;
            if (rhs < 0) continue;

            long long diff = a[src] - a[j];
            if (diff < 0) diff = -diff;

            if (diff == rhs) {
                ++res;
            }
        }
    }

    return res % MOD;
}

// k == 0
long long solveK0() {
    long long res = 0;

    for (int L = 0; L < n; ++L) {
        // 栈中元素：{当前点, 父亲, 到 L 的距离, 路径上在它之前满足条件的点数}
        // cnt 不包含当前点。
        struct State {
            int u, p, d, cnt;
        };

        stack<State> st;

        for (int v : g[L]) {
            // L 本身一定满足 a[L] - 0 == a[L]
            st.push({v, L, 1, 1});
        }

        while (!st.empty()) {
            auto cur = st.top();
            st.pop();

            int u = cur.u;
            int p = cur.p;
            int d = cur.d;
            int cnt = cur.cnt;

            bool ok = (a[u] - d == a[L]);
            int ncnt = cnt;

            if (ok) {
                ncnt = cnt + 1;
                // ncnt 至少为 2
                res += pow2v[ncnt - 2];
                if (res >= MOD) res -= MOD;
            }

            for (int v : g[u]) {
                if (v == p) continue;
                st.push({v, u, d + 1, ncnt});
            }
        }
    }

    return res % MOD;
}

// 处理 k < 0 且 -k = 2r，r > 0
long long solveNegEven(int r) {
    long long res = 0;

    for (int L = 0; L < n; ++L) {
        vector<int> parent(n, -1);
        vector<int> depth(n, 0);
        vector<vector<int>> children(n);
        vector<int> idxInParent(n, -1);

        vector<int> upR(n, -1);     // 第 r 个祖先
        vector<int> childR(n, -1);  // 第 r-1 个祖先，即 w 下到 q 的分支儿子

        vector<int> tin(n, 0), tout(n, 0);
        vector<int> path(n, 0);
        int timer = 0;

        function<void(int, int, int)> build = [&](int u, int p, int dep) {
            parent[u] = p;
            depth[u] = dep;
            path[dep] = u;
            tin[u] = ++timer;

            if (dep >= r) {
                upR[u] = path[dep - r];
                childR[u] = path[dep - r + 1];
            }

            for (int v : g[u]) {
                if (v == p) continue;
                children[u].push_back(v);
                idxInParent[v] = (int)children[u].size() - 1;
                build(v, u, dep + 1);
            }

            tout[u] = timer;
        };

        build(L, -1, 0);

        vector<vector<int>> bucket(n);
        vector<long long> gval(n, 0);

        long long target = a[L] - 2LL * r;

        for (int q = 0; q < n; ++q) {
            if (q == L) continue;

            int d = depth[q];
            if (d < 2 * r) continue;

            if (a[q] - d != target) continue;

            // 同权最小点中，L 必须是标号最小的那个
            if (d == 2 * r && q < L) continue;

            bucket[d].push_back(q);
        }

        Fenwick fw(n);
        vector<vector<int>> groups(n);

        for (int d = n - 1; d >= 0; --d) {
            if (bucket[d].empty()) continue;

            vector<int> usedW;

            for (int q : bucket[d]) {
                int w = upR[q];
                if (groups[w].empty()) usedW.push_back(w);
                groups[w].push_back(q);
            }

            for (int w : usedW) {
                auto &Q = groups[w];

                // 只包含深度 > d 的已经处理过的候选点
                long long totalD_w = fw.queryRange(tin[w], tout[w]);

                sort(Q.begin(), Q.end(), greater<int>());

                long long suffD = 0;
                int cntGreater = 0;

                for (int q : Q) {
                    int bq = childR[q]; // w 的儿子
                    long long Dbq = fw.queryRange(tin[bq], tout[bq]);

                    long long totalD = totalD_w - Dbq;
                    totalD %= MOD;
                    if (totalD < 0) totalD += MOD;

                    long long S0 = pow2v[cntGreater];

                    long long term;
                    if (cntGreater == 0) {
                        term = totalD;
                    } else {
                        term = pow2v[cntGreater] * totalD % MOD;
                        term -= pow2v[cntGreater - 1] * suffD % MOD;
                        term %= MOD;
                        if (term < 0) term += MOD;
                    }

                    gval[q] = (S0 + term) % MOD;

                    suffD += Dbq;
                    if (suffD >= MOD) suffD -= MOD;

                    ++cntGreater;
                }

                Q.clear();
            }

            // 同一深度的点必须全部算完之后再加入 Fenwick
            for (int q : bucket[d]) {
                fw.add(tin[q], gval[q]);
                res += gval[q];
                if (res >= MOD) res -= MOD;
            }
        }
    }

    return res % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    pow2v[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        pow2v[i] = pow2v[i - 1] * 2 % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        cin >> n >> k;

        g.assign(n, {});
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            --u;
            --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        a.resize(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        long long ans = n % MOD;

        if (k > 0) {
            ans += countPairs(k);
            ans %= MOD;
        } else if (k == 0) {
            ans += solveK0();
            ans %= MOD;
        } else {
            long long w = -k;

            if (w % 2 == 1) {
                ans += countPairs(k);
                ans %= MOD;
            } else {
                int r = (int)(w / 2);
                ans += solveNegEven(r);
                ans %= MOD;
            }
        }

        cout << ans % MOD << '\n';
    }

    return 0;
}