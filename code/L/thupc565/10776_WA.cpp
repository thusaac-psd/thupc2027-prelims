//蒟蒻一枚 RP++
#include <bits/stdc++.h>
#define Mem(a,b) memset((a),(b),sizeof((a)))
#define eb emplace_back
#define pb push_back
using namespace std;
using i64 = long long;
using uint = unsigned int;
using ui64 = unsigned long long;
using i128 = __int128;
constexpr int N = 2e3 + 15, mod = 1e9 + 7;
constexpr int inf = 1e9;
constexpr double eps = 1e-6, PI = 3.14159265358979323846264;

bool MS;

struct modint {
    int x;
    modint(i64 v = 0) : x(v % mod) {if (x < 0) x += mod;}
    inline modint& operator += (const modint& t) {x += t.x; if (x >= mod) x -= mod; return *this;}
    inline modint& operator -= (const modint& t) {x -= t.x; if (x < 0) x += mod; return *this;}
    inline modint& operator *= (const modint& t) {x = 1ll * t.x * x % mod; return *this;}
    inline modint operator + (const modint& b) const {modint t = *this; t += b; return t;}
    inline modint operator - (const modint& b) const {modint t = *this; t -= b; return t;}
    inline modint operator * (const modint& b) const {modint t = *this; t *= b; return t;}
    inline bool operator == (const modint& b) const {modint t = *this; return t.x == b.x;}
    inline bool operator != (const modint& b) const {modint t = *this; return t.x != b.x;}
    friend inline ostream& operator << (ostream &oc, const modint& t) {oc << t.x; return oc;}
};

int n, k;
vector<int> g[N];
int a[N];
int dis[N][N];

inline modint qpow(modint a, i64 b) {
    modint ans = 1;
    for (; b; b >>= 1, a *= a) if (b & 1) ans *= a;
    return ans;
}

void dfs(int u, int fa, int rt) {
    for (int v : g[u]) {
        if (v == fa) continue;
        dis[rt][v] = dis[rt][u] + 1;
        dfs(v, u, rt);
    }
}

inline void solve () {
    cin >> n >> k;
    for (int i = 0; i <= n + 10; ++ i) {
        g[i].clear();
        for (int j = 0; j <= n + 10; ++ j) dis[i][j] = 0;
    }
    for (int i = 1; i < n; ++ i) {
        int u, v;
        cin >> u >> v;
        g[u].eb(v), g[v].eb(u);
    }
    for (int i = 1; i <= n; ++ i) cin >> a[i];
    for (int i = 1; i <= n; ++ i) {
        dis[i][i] = 0;
        dfs(i, 0, i);
    }
    modint ans = 0;
    if (k > 0 || (k < 0 && ((-k) & 1))) {
        for (int i = 1; i <= n; ++ i) {
            for (int j = i + 1; j <= n; ++ j) {
                if (abs(a[i] - a[j]) == dis[i][j] + k) ans += 1;
            }
        }
        cout << ans + n << "\n";
        return ;
    } else {
        for (int i = 1; i <= n; ++ i) {
            int cnt = 0;
            i64 cur = a[i] + k;
            for (int v = 1; v <= n; ++ v) {
                if (v == i) continue;
                if (a[v] - dis[i][v] == cur) {
                    if (a[v] > a[i] || (a[v] == a[i] && v > i)) {
                        ++ cnt;
                    }
                }
            }
            ans = (ans + qpow(2, cnt));
        }
        cout << ans << "\n";
    }
}

bool MT;

int main () {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T_T;
    cin >> T_T;
    while (T_T --) solve ();
#ifndef ONLINE_JUDGE
    clog << "Memory:" << (&MS - &MT) / 1048576.0 << "MB Time:" << clock() << "ms" << endl;
#endif
    return 0;
}
/*
1. 该开 long long 的地方你开了吗？
2. 你的数组开够了吗？
3. 该取模的地方你取模了吗？
4. 你有没有理解错题意？
5. 这道题的题眼（关键条件）是什么？凭什么它让你想到了这个算法？
6. 你有没有细致的捋过整个思路？
7. 一定要写算法流程！
8. 想到了再写
*/

//Vanitas vanitatum, et omina vanitas.