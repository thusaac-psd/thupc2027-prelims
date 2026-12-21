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
int K, flag = 0, tot = 0, now = 0;
int dep[N], pom[N], fa[N], L[N], R[N], top1[N], top2[N], opt[N];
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
inline void DFS(int x, int f) {
    dep[x] = dep[f] + 1;
    opt[++now] = x;
    if (flag) {
        if (K != 0 && dep[x] - (-K / 2) >= 0) top1[x] = opt[dep[x] - (-K / 2) + 1];
        else top1[x] = -1;
        if (dep[x] - (-K / 2) >= 1) top2[x] = opt[dep[x] - (-K / 2)];
        else top2[x] = -1;
    }
    else top1[x] = top2[x] = -1;
    L[x] = ++tot, fa[x] = f;
    for (auto u : e[x]) 
        if (u != fa[x]) DFS(u, x);
    R[x] = tot;
    now--;
}
template<class T>
struct BIT {
    const int n;
    vector<T> s;
    BIT(int n) : n(n), s(n + 5) {}
    inline void Modify(int x, T v) {
        if (x <= 0) return ;
        for (; x <= n; x += x & (-x)) s[x] += v;
    }
    inline T Query(int x) {
        T ans = 0;
        for (; x; x -= x & (-x)) ans += s[x];
        return ans;
    }
};
inline void Solve() {
    int n; flag = 1;
    n = read(); K = read();
    int ans = n;
    for (int i = 1; i < n; i++) {
        int u = read(), v = read();
        e[u].push_back(v), e[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) a[i] = {read(), i};
    sort(a + 1, a + n + 1);
    pom[0] = 1;
    for (int i = 1; i <= n; i++) pom[i] = pom[i - 1] * 2 % MOD;
    if (K > 0 || (K % 2 != 0)) flag = 0;
    for (int i = 1; i <= n; i++) {
        int id1 = a[i].se; 
        now = tot = 0;
        DFS(id1, 0);
        BIT<int> T(n + 3);
        for (int j = i - 1; j >= 1; j--) {
            int id2 = a[j].se, C = a[j].fi + dep[id2];
            if (a[i].fi - a[j].fi != dep[id2] + K - 1) continue;
            Add(ans, 1);
            if (flag) {
                int sum = T.Query(L[id2]);
                Add(ans, (pom[sum] - 1 + MOD) % MOD);
                int up1 = top1[id2], up2 = top2[id2];
                // cout << id2 << " " << up1 << " " << up2 << endl;
                if (up1 != -1) {
                    T.Modify(L[up1], -1);
                    T.Modify(R[up1] + 1, 1);
                }
                if (up2 != -1) {
                    T.Modify(L[up2], 1);
                    T.Modify(R[up2] + 1, -1);
                }
            }
        }
        // cout << "DEBUG" << " " << ans << endl;
    }
    printf("%lld\n", ans);
    for (int i = 1; i <= n; i++) 
        e[i].clear(), L[i] = R[i] = dep[i] = top1[i] = top2[i] = 0;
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


1
10 -6
2 1
3 2
4 1
5 4
6 5
7 5
8 4
9 3
10 6
-3 1 -2 -4 -3 -2 -4 0 -2 -3 


12
*/