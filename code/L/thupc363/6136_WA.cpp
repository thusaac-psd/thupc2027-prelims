#include <bits/stdc++.h>
using namespace std;

const int N = 2005;
// const int V = ;
const int mod = 1e9 + 7;
typedef unsigned us;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair <int, int> pii;
typedef vector <int> vi;
typedef vector <pii> vpi;
typedef vector <ll> vl;
template <class T> using pq = priority_queue <T>;
template <class T> using pqg = priority_queue <T, vector <T>, greater <T> >;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)

#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back

template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }

#define LB(k) ((k) & -(k))
#define ppc __builtin_popcount
#define ppcl __builtin_popcountll
#define clz __builtin_clz
#define clzl __builtin_clzll
#define ctz __builtin_ctz
#define ctzl __builtin_ctzll
#define ffs __builtin_ffs
#define ffsl __builtin_ffsll
#define prty __builtin_parity
#define prtyl __builtin_parityll
#define all(x) x.begin(), x.end()
#define All(x, n) x + 1, x + n + 1
#define rall(x) x.rbegin(), x.rend()
#define GSM accumulate
#define PSM partial_sum
#define DIF adjacent_difference
#define ilv inline void
#define ili inline int

namespace IO {
    // char buf[1 << 23], *p1 = buf, *p2 = buf;
    // #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2) ? EOF : *p1++)
    template <class T> void rd(T &a, unsigned c = 0, unsigned f = 0) {
        while (c = getchar(), c < 48 || c > 57) f |= c == '-';
        for (a = 0; c >= 48 && c <= 57; c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
        f && (a = -a);
    }
    template <class T> void wrt(T x) { if (x < 0) putchar('-'), x = -x; if (x > 9) wrt(x / 10); putchar(x % 10 ^ 48); }
} using IO::rd; using IO::wrt;

ilv ad(int &a, int b) { (a += b) >= mod && (a -= mod); }

int n, k, a[N], u, v;
vi T[N];

namespace Sol1 {
    int rt;
    int f[N];
    int ans = 0;
    void dfs(int u, int fa, int dis) {
        if (u == rt) {
            f[u] = 1;
            ad(ans, 1);
        } else {
            f[u] = f[fa];
            if (a[u] - a[rt] == dis) {
                ad(ans, f[fa]);
                ad(f[u], f[fa]);
            }
        }
        for (auto v : T[u]) if (v != fa) dfs(v, u, dis + 1);
    }
    void main() {
        ans = 0;
        rep(i, 1, n) {
            rt = i;
            dfs(rt, 0, 0);
        }
        wrt(ans), putchar(10);
    }
}

namespace Sol2 {
    int ans, rt;
    void dfs(int u, int fa, int dis) {
        if (u < rt && abs(a[u] - a[rt]) == dis + k) ans++;
        for (auto v : T[u]) if (v != fa) dfs(v, u, dis + 1);
    }
    void main() {
        ans = n;
        rep(i, 1, n) {
            rt = i;
            dfs(rt, 0, 0);
        }
        wrt(ans), putchar(10);
    }
}

namespace Sol3 {
    int ans, rt;
    void dfs(int u, int fa, int dis) {
        if (u < rt && abs(a[u] - a[rt]) == dis + k) ans++;
        for (auto v : T[u]) if (v != fa) dfs(v, u, dis + 1);
    }
    int A[N];
    unordered_map <int, int> mp;
    void lsh() {
        unordered_map <int, int> Nw; mp.swap(Nw);
        rep(i, 1, n) mp[a[i]] = i;
        rep(i, 1, n) A[i] = mp[a[i]];
    }
    int f[N][2][4][2], g[N][2][4][2];
    void dfs2(int u, int fa, int dis) {
        if (dis == -k) {
            int ky = A[u];
            rep(j, 0, 1) rep(k, 0, 3) rep(p, 0, 1) {
                ad(g[ky][j][min(k + 1, 3)][p], f[0][j][k][p]);
                ad(g[ky][j][min(k + 1, 3)][p], f[ky][j][k][p]);
            }
        }
        {
            int v = a[u] + dis + k;
            if (a[u] < v) {
                int ky = mp[v];
                if (ky) {
            // if (rt == 2 && u == 6) cout << "!! " << v << " " << ky << endl;
                    rep(k, 0, 3) rep(p, 0, 1) {
                        ad(g[ky][1][k][p], f[0][0][k][p]);
                        ad(g[ky][1][k][p], f[ky][0][k][p]);
                    }
                }
            }
        }
        {
            int v = a[u] - dis - k;
            if (v < a[u]) {
                int ky = mp[v];
                if (ky) {
                    rep(j, 0, 1) rep(k, 0, 3) {
                        ad(g[ky][j][k][1], f[0][j][k][0]);
                        ad(g[ky][j][k][1], f[ky][j][k][0]);
                    }
                }
            }
        }
        for (auto v : T[u]) if (v != fa) dfs2(v, u, dis + 1);
    }
    void main() {
        ans = n;
        rep(i, 1, n) {
            rt = i;
            dfs(rt, 0, 0);
        }
        if (k % 2 == 0) {
            k /= 2;
            lsh();
            // cout << "!! " << ans << endl;
            rep(i, 1, n) {
                rt = i;
                memset(f, 0, sizeof(f));
                f[0][0][0][0] = 1;
                for (auto v : T[i]) {
                    memset(g, 0, sizeof(g));
                    dfs2(v, i, 1);
                    rep(j, 0, n) rep(k, 0, 1) rep(p, 0, 3) rep(q, 0, 1) ad(f[j][k][p][q], g[j][k][p][q]);
                }
                rep(j, 0, n) rep(k, 0, 1) rep(p, 0, 3) rep(q, 0, 1) if (k + p + q >= 3) ad(ans, f[j][k][p][q]);
                // cout << i << "  " << ans << endl;
            }
        }
        wrt(ans), putchar(10);
    }
}

int cter;

void solve() {
    rd(n), rd(k);
    rep(i, 1, n) T[i].clear();
    repr(i, 1, n) {
        rd(u), rd(v);
        T[u].pb(v), T[v].pb(u);
    }
    rep(i, 1, n) rd(a[i]);
    // if (++cter == 792) {
    //     cerr << n << " " << k << endl;
    //     rep(u, 1, n) for (auto v : T[u]) if (u < v) cerr << u << " " << v << endl;
    //     rep(i, 1, n) cerr << a[i] << " "; cout << endl;
    // }
    if (k == 0) return Sol1::main();
    else if (k > 0) return Sol2::main();
    return Sol3::main();
}
int main() {
    // freopen("in.in", "r", stdin);
    // freopen("out.out", "w", stdout);
    int T = 1;
    if (1) rd(T);
    while (T--) solve();
}
/*
1
6 -2
1 2
1 6
2 3
2 4
2 5
9 -8 -4 -4 -10 -5

ans:10
*/