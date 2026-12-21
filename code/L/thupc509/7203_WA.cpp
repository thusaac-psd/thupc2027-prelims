#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define MULT_TEST 1
using namespace std;
typedef long double ldb;
typedef unsigned long long ull;
const int INF = 0x3f3f3f3f;
const int MOD = 1000000007;
const int N = 2005;
pair<int, int> a[N];
int tot = 0, dep[N], pom[N];
int dfn[N], f[13][N], lg[N];
vector<int> e[N];
inline int read() {
    int w = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        w = (w << 1) + (w << 3) + ch - 48;
        ch = getchar();
    }
    return w * f;
}
inline void Add(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
}
inline void Del(int &x, int y) {
    x -= y;
    if (x < 0) x += MOD;
}
inline int Pow(int a, int b) {
    int ans = 1;
    if (a >= MOD) a %= MOD;
    for (; b; b >>= 1) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
    }
    return ans;
}
inline int get(int x, int y) {
    return dfn[x] < dfn[y] ? x : y;
}
inline void DFS(int x, int fa) {
    f[0][dfn[x] = ++tot] = fa;
    dep[x] = dep[fa] + 1;
    for (auto u : e[x]) 
        if (u != fa) DFS(u, x);
}
inline void DFS2(int x, int fa) {
    dep[x] = dep[fa] + 1;
    for (auto u : e[x]) 
        if (u != fa) DFS2(u, x);
}
inline void Prework(int n, int r) {
    tot = 0;
    DFS(r, 0); lg[1] = 0;
    for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
    for (int j = 1; j <= lg[n]; j++)
        for (int i = 1; i + (1 << j) - 1 <= n; i++)
            f[j][i] = get(f[j - 1][i], f[j - 1][i + (1 << (j - 1))]);
}
inline int LCA(int u, int v) {
    if (u == v) return u;
    u = dfn[u]; v = dfn[v];
    if (u > v) swap(u, v);
    int p = lg[v - u++];
    return get(f[p][u], f[p][v - (1 << p) + 1]);
}
inline void Solve() {
    int n, K;
    n = read(); K = read();
    int ans = n;
    for (int i = 1; i < n; i++) {
        int u = read(), v = read();
        e[u].push_back(v), e[v].push_back(u);
    }
    Prework(n, 1);
    for (int i = 1; i <= n; i++) a[i] = {read(), i};
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        int id1 = a[i].se, sum = 0;
        for (int j = i + 1; j <= n; j++) {
            int id2 = a[j].se, k = LCA(id1, id2);
            if (a[j].fi - a[i].fi == dep[id1] + dep[id2] - 2 * dep[k] + K) sum++;
        }
        Add(ans, sum);
    }
    if (K > 0 || (K % 2 != 0)) return printf("%lld\n", ans), void();
    pom[0] = 1;
    for (int i = 1; i <= n; i++) pom[i] = pom[i - 1] * 2 % MOD;
    for (int i = 1; i <= n; i++) {
        int id1 = a[i].se;
        DFS2(id1, 0);
        map<int, int> mp;
        for (int j = 1; j < i; j++) mp[a[j].fi + dep[a[j].se]]++;
        for (int j = 1; j < i; j++) {
            int id2 = a[j].se, C = a[j].fi + dep[id2];
            if (a[i].fi - a[j].fi == dep[id2] + K - 1) {
                int c = mp[C]; mp[C] = 0;
                Add(ans, (pom[c] - c - 1 + MOD) % MOD);
            } 
        }
    }
    printf("%lld\n", ans);
    for (int i = 1; i <= n; i++) e[i].clear();
}
signed main() {
    int _ = 1;
#if MULT_TEST
    _ = read();
#endif 
    while (_--) Solve();
    return 0;
}
/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0
*/