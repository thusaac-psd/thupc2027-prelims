#include <bits/stdc++.h>

using namespace std;
#define int long long
#define P 1000000007

class Case1 {
    vector<int> d;

    void dfs(int x, int f, int depth) {
        d[x] = depth;
        for (int i : e[x]) if (i != f) dfs(i, x, depth + 1);
    }

public:
    int n, k;
    vector<vector<int>> e;
    vector<int> a;

    Case1(int n, int k, const vector<vector<int>>& e, const vector<int>& a) :
        n(n), k(k), e(e), a(a) {}

    int solve(int sup = INT_MAX) {
        d = vector<int>(n + 1);
        int ans = n;
        for (int i = 2; i <= n; ++i) {
            dfs(i, 0, 0);
            for (int j = 1; j < i; ++j)
                if (d[j] + k == abs(a[i] - a[j]) && d[j] <= sup)
                    ++ans;
        }
        return ans;
    }
};

class Case2 {
    int rt, ans;

    void dfs(int x, int f, int d, int c) {
        if (f && d == a[x] - a[rt]) {
            ans = (ans + c) % P;
            c = 2 * c % P;
        }
        for (int i : e[x]) if (i != f) dfs(i, x, d + 1, c);
    }

public:
    int n, k;
    vector<vector<int>> e;
    vector<int> a;

    Case2(int n, int k, const vector<vector<int>>& e, const vector<int>& a) :
        n(n), k(k), e(e), a(a) {}

    int solve() {
        ans = n;
        for (rt = 1; rt <= n; ++rt) dfs(rt, 0, 0, 1);
        return ans;
    }
};

class Case3 {
    int X, ans;
    vector<int> path, cnt, f;

    void dfs(int x, int fa, int d) {
        path[d] = x;
        if (a[x] > a[path[0]] || a[x] == a[path[0]] && x > path[0])
            if (d >= X && d == a[x] - a[path[0]] - k)
                ++cnt[path[d - X + 1]];
        vector<int> son(1);
        for (int u : e[x]) if (u != fa) {
            son.push_back(u);
            dfs(u, x, d + 1);
            f[x] = (f[x] + f[u]) % P;
        }

        int m = son.size() - 1;
        vector<long long> pre(m + 1, 1), suf(m + 2, 1);
        for (int i = 1; i <= m; ++i) pre[i] = pre[i - 1] * (cnt[son[i]] + 1) % P;
        for (int i = m; i; --i) suf[i] = suf[i + 1] * (cnt[son[i]] + 1) % P;
        f[x] = (f[x] + suf[1] + P - 1) % P;
        for (int i = 1; i <= m; ++i)
            f[x] = (f[x] + (pre[i - 1] * suf[i + 1] % P + P - 1) * f[son[i]]) % P;
    }

public:
    int n;
    long long k;
    vector<vector<int>> e;
    vector<int> a;

    Case3(int n, int k, const vector<vector<int>>& e, const vector<int>& a) :
        n(n), k(k), e(e), a(a) {}

    int solve() {
        X = (-k) / 2;
        ans = Case1(n, k, e, a).solve(X - 1);
        path = vector<int>(n);
        for (int i = 1; i <= n; ++i) {
            cnt = f = vector<int>(n + 1);
            dfs(i, 0, 0);
            ans = (ans + f[i]) % P;
        }
        return ans;
    }
};

class Solve {
    int n, k;
    vector<vector<int>> e;
    vector<int> a;
public:
    void solve() {
        scanf("%lld%lld", &n, &k);
        e = vector<vector<int>>(n + 1);
        a = vector<int>(n + 1);
        for (int i = 1; i < n; ++i) {
            int u, v; scanf("%lld%lld", &u, &v);
            e[u].push_back(v); e[v].push_back(u);
        }
        for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
        int ans = k > 0 || (k % 2 + 2) % 2 == 1 ? Case1(n, k, e, a).solve() :
                k == 0 ? Case2(n, k, e, a).solve() : Case3(n, k, e, a).solve();
        printf("%lld\n", (ans % P + P) % P);
    }
};

signed main() {
    int T; scanf("%lld", &T);
    while (T--) { Solve().solve(); }
    return 0;
}