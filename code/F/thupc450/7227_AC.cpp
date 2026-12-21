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

const int mod = 998244353;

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

#define N 100
int fac[N + 5], inv[N + 5];
void init() {
	fac[0] = 1;
	for (int i = 1; i <= N; i++) fac[i] = (LL)fac[i - 1] * i % mod;
	inv[N] = qpow(fac[N], mod - 2);
	for (int i = N; i; i--) inv[i - 1] = (LL)inv[i] * i % mod;
}
int C(int n, int m) { return n < m ? 0 : (LL)fac[n] * inv[m] % mod * inv[n - m] % mod;}
#undef N

int n;
LL a[200005];
pii b[200005];
int c[70][70];
vector<int> pos[70][70];

pii chk(LL x) {
    int c1 = 0, c2 = 0;
    while (x % 2 == 0) x >>= 1, c1++;
    while (x % 3 == 0) x /= 3, c2++;
    if (x != 1) return mkp(-1, -1);
    return mkp(c1, c2);
}

void work() {
    n = read(); LL g = 0;
    for (int i = 1; i <= n; i++) a[i] = read(), g = __gcd(g, a[i]);
    LL sum = 0;
    for (int i = 1; i <= n; i++) {
        a[i] /= g, b[i] = chk(a[i]);
        if (b[i].fi == -1) return printf("No\n"), void();
        sum += a[i];
    }
    pii tot = chk(sum);
    if (tot.fi < 0) return printf("No\n"), void();
    memset(c, 0, sizeof c);
    for (int i = 0; i <= 50; i++)
        for (int j = 0; j < 70; j++) pos[i][j].clear();
    for (int i = 1; i <= n; i++) {
        b[i].fi = tot.fi - b[i].fi, b[i].se = tot.se - b[i].se;
        if (b[i].fi < 0 || b[i].se < 0) return printf("No\n"), void();
        c[b[i].se][b[i].fi]++, pos[b[i].se][b[i].fi].pb(i);
        // cout << b[i].se << ' ' << b[i].fi << endl;
    }
    vector<vector<int> > ans;
    for (int i = 50; i; i--) {
        vector<pair<int, pii> > bin;
        for (int j = 0; j <= 60; j++) {
            int t = 0;
            if (c[i][j] < 0) t = -c[i][j];
            else if (c[i][j] % 3 != 0) t = 3 - (c[i][j] % 3);
            if (t > n) return printf("No\n"), void();
            c[i][j] += t, c[i][j + 1] -= t * 2;
            for (int k = 1; k <= t; k++) bin.pb(mkp(2, mkp(i, j + 1)));
        }
        if (c[i][61] != 0) return printf("No\n"), void();
        reverse(bin.begin(), bin.end());
        for (auto x : bin) {
            pii t = x.se; vector<int> tmp;
            for (int j = 0; j < x.fi; j++) tmp.pb(pos[t.fi][t.se].back()), pos[t.fi][t.se].pop_back();
            sort(tmp.begin(), tmp.end()), ans.pb(tmp);
            pos[t.fi][t.se - 1].pb(tmp[0]);
        }
        for (int j = 0; j < 60; j++) {
            int t = c[i][j] / 3;
            for (int k = 1; k <= t; k++) {
                vector<int> tmp;
                for (int q = 0; q < 3; q++) tmp.pb(pos[i][j].back()), pos[i][j].pop_back();
                sort(tmp.begin(), tmp.end()), ans.pb(tmp);
                pos[i - 1][j].pb(tmp[0]);
            }
            c[i - 1][j] += t;
        }
    }
    for (int i = 60; i; i--) {
        if (c[0][i] & 1) return printf("No\n"), void();
        int t = c[0][i] / 2;
        for (int k = 1; k <= t; k++) {
            vector<int> tmp;
            for (int q = 0; q < 2; q++) tmp.pb(pos[0][i].back()), pos[0][i].pop_back();
            sort(tmp.begin(), tmp.end()), ans.pb(tmp), pos[0][i - 1].pb(tmp[0]);
        }
        c[0][i - 1] += t;
    }
    printf("Yes\n");
    printf("%d\n", sz(ans));
    for (vector<int> x : ans) {
        printf("%d", sz(x));
        for (int y : x) printf(" %d", y);
        putchar('\n');
    }
}

bool Mst;
signed main() {
    // freopen("1.in", "r", stdin);
    int t = read();
    while (t--) work();
	return 0;
}