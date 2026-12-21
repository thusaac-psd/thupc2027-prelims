#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;
const int mod = 1e9 + 7;
int T, n, k, d, a[2005];
vector<int> g[2005];

namespace s1 {
    int dfs(int u, int fa, int rt, int dep) {
        int ret = u != rt && abs(a[u] - a[rt]) == dep + k;
        for (int v : g[u]) if (v != fa)
            ret += dfs(v, u, rt, dep + 1);
        return ret;
    } int solve() {
        // 一个点 or 两个点
        int ans = 0;
        for (int i = 1; i <= n; i ++)
            ans += dfs(i, 0, i, 0);
        return ans / 2 + n;
    }
} namespace s2 {
    ll f[2005];
    int dfs(int u, int fa, int rt, int dep) {
        bool ok = a[u] > a[rt] || (a[u] == a[rt] && u >= rt);
        ok = ok && abs(a[u] - a[rt]) == dep + k;
        ll ssm = 0; for (int v : g[u]) if (v != fa)
            ssm += dfs(v, u, rt, dep + 1);
        f[u] = (ok + (u != rt)) * ssm + ok;
        return f[u] %= mod;
    } int solve() {
        // 有序链
        ll ret = 0;
        for (int i = 1; i <= n; i ++)
            ret += dfs(i, 0, i, 0);
        return ret % mod;
    }
} namespace s3 {
    int stk[2005], cnt[2005], cnt2[2005];
    int dfs(int u, int fa, int rt, int dep) {
        bool ok = a[u] > a[rt] || (a[u] == a[rt] && u >= rt);
        ok = ok && abs(a[u] - a[rt]) == dep + k;
        stk[dep] = u; if (ok) cnt[stk[dep - d + 1]] ++;
        ll ret = 0;
        for (int v : g[u]) if (v != fa) {
            ret += dfs(v, u, rt, dep + 1);
            // cnt2[u] += cnt2[v] + cnt[v];
        } static vector<ll> sf; sf.clear();
        sf.resize(g[u].size() + 1, 1);
        for (int idx = (int)g[u].size() - 1; idx >= 0; idx --) {
            int v = g[u][idx];
            if (v == fa) sf[idx] = sf[idx + 1];
            else sf[idx] = sf[idx + 1] * (1 + cnt[v]) % mod;
        } for (ll idx = 0, pf = 1; idx < (ll)g[u].size(); idx ++) {
            int v = g[u][idx];
            if (v == fa) continue;
            ret += (pf * sf[idx + 1]-1+mod) % mod * cnt2[v] % mod;
            pf = pf * (1 + cnt[v]) % mod;
        } ret += sf[0] - 1;
        return cnt2[u]=(ret % mod + mod) % mod;
    } int solve() {
        ll ret = n;
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= n; j ++) cnt[j] = 0;
            for (int j = 1; j <= n; j ++) cnt2[j] = 0;
            int dv = dfs(i, 0, i, 0);
            // cerr << "rt" << i << ": " << dv << endl;
            ret += dv;
        } return ret % mod;
    }
} 

int solve() {
    if (d == -1) return s1 :: solve();
    if (d == 0) return s2 :: solve();
    return s3 :: solve();
}

int main() {
    ios :: sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    for (cin >> T; T --; ) {
        cin >> n >> k;
        for (int i = 1; i <= n; i ++) g[i].clear();
        for (int i = 1; i < n; i ++) {
            int u, v; cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        } d = -k / 2;
        if (d < 0 || k % 2) d = -1;
        for (int i = 1; i <= n; i ++) cin >> a[i];
        cout << solve() << '\n';
    } return 0;
}

/*
1
4 -2
1 2
2 3
2 4
0 1 0 0
// expected: 3 + 0 + 1 + 0 + 4
// output:   5 + 0 + 2 + 0 + 4
*/