#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define sz(x) (int)x.size()
#define ppc(x) __builtin_popcount(x)
#define pb push_back
using namespace std;
bool Med;

LL read() {
	LL s = 0, f = 1;
	char ch = getchar();
	while (ch < '0' || ch > '9')
		f = (ch == '-' ? -1 : 1), ch = getchar();
	while (ch >= '0' && ch <= '9')
		s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
	return s * f;
}

template<typename T> void chkmn(T &x, T y) {x = x > y ? y : x;}
template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}

const int mod = 1e9 + 7;

int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = (LL)res * a % mod;
		a = (LL)a * a % mod, b >>= 1;
	}
	return res;
}

auto fplus = [](int x, int y) {return x + y < mod ? x + y : x + y - mod;};
auto fminus = [](int x, int y) {return x >= y ? x - y : x + mod - y;};
auto Fplus = [](int &x, int y) {x = fplus(x, y);};
auto Fminus = [](int &x, int y) {x = fminus(x, y);};

#define N 10000
int fac[N + 5], inv[N + 5], iv[N + 5];
void init() {
	fac[0] = 1;
	for (int i = 1; i <= N; i++) fac[i] = (LL)fac[i - 1] * i % mod;
	inv[N] = qpow(fac[N], mod - 2);
	for (int i = N; i; i--) inv[i - 1] = (LL)inv[i] * i % mod;
    for (int i = 1; i <= N; i++) iv[i] = 1ll * inv[i] * fac[i - 1] % mod;
}
int C(int n, int m) { return n < m ? 0 : (LL)fac[n] * inv[m] % mod * inv[n - m] % mod;}
#undef N

const int MAXN = 2e3 + 5;

int n, m, k, a[MAXN], o[MAXN], id[MAXN], ans;
vector<int> e[MAXN];
int dep[MAXN], fa[MAXN];
bool ok[MAXN];
int dfn[MAXN], rnk[MAXN], tim, sz[MAXN];

void dfs(int x) {
    dep[x] = dep[fa[x]] + 1, sz[x] = 1, dfn[x] = ++tim, rnk[tim] = x;
    for (int y : e[x])
        if (fa[x] != y) fa[y] = x, dfs(y), sz[x] += sz[y];
}

struct BIT {
    #define lb(x) (x & (-x))
    int sum[MAXN];
    void mdf(int x, int v) {
        while (x <= n) sum[x] += v, x += lb(x);
    }
    int qry(int x) {
        int res = 0;
        while (x) res += sum[x], x -= lb(x);
        return res;
    }
    int qry(int l, int r) {return qry(r) - qry(l - 1);}
} t[MAXN];

int f[MAXN], num[MAXN];

void dfs2(int x) {
    int pro = 1, sum = 0;
    if (!m && ok[x]) pro++, sum++;
    for (int y : e[x])
        if (y != fa[x]) {
            num[y] = t[min(n + 1, dep[x] + m)].qry(dfn[y], dfn[y] + sz[y] - 1);
            pro = 1ll * pro * (num[y] + 1) % mod, Fplus(sum, num[y]);
        }
    f[x] = fminus(pro, 1), Fplus(ans, fminus(f[x], sum));
    for (int y : e[x]) {
        if (y == fa[x]) continue;
        dfs2(y);
        int tmp = 1ll * pro * iv[num[y] + 1] % mod;
        Fplus(f[x], 1ll * f[y] * tmp % mod), Fplus(ans, 1ll * f[y] * fminus(tmp, 1) % mod);
    }
}

int work() {
    n = read(), k = read(), m = (-k) / 2;
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i < n; i++) {
        int u = read(), v = read();
        e[u].pb(v), e[v].pb(u);
    }
    for (int i = 1; i <= n; i++) a[i] = read(), o[i] = i;
    sort(o + 1, o + n + 1, [](int x, int y) {return a[x] < a[y];});
    for (int i = 1; i <= n; i++) id[o[i]] = i;
    ans = 0;
    for (int r = 1; r <= n; r++) {
        Fplus(ans, 1), fa[r] = 0, tim = 0, dep[0] = -1, dfs(r);
        for (int i = 1; i <= n; i++) ok[i] = id[i] > id[r] && (a[i] - a[r]) == dep[i] + k;
        // for (int i = 1; i <= n; i++) cout << dep[i] << ' ' << dfn[i] << ' ' << ok[i] << endl;
        for (int i = 1; i <= n; i++) Fplus(ans, ok[i]);
        if (k > 0 || k & 1) continue;
        for (int i = 1; i <= n; i++)
            if (ok[i]) t[dep[i]].mdf(dfn[i], 1);
        
        dfs2(r);

        for (int i = 1; i <= n; i++)
            if (ok[i]) t[dep[i]].mdf(dfn[i], -1);
    }
    return ans;
}

bool Mst;
signed main() {
    // freopen("1.in", "r", stdin);
    int t = read(); init();
    while (t--) printf("%d\n", work());
    // cerr << 1.0 * clock() / CLOCKS_PER_SEC << endl;
	return 0;
}