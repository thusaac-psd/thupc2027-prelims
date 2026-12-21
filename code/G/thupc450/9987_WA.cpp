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

const int MAXN = 3e5 + 5;

int n, m, s, k, q[MAXN];
vector<int> e[MAXN], g[MAXN];

struct Node {
    int u, v, w;
} edge[MAXN], e2[MAXN];
int c;

bool vis1[MAXN], vis2[MAXN];

void dfs1(int x) {
    if (vis1[x]) return ;
    vis1[x] = 1;
    for (int y : e[x]) dfs1(y);
}

void dfs2(int x) {
    if (vis2[x]) return ;
    vis2[x] = 1;
    for (int y : e[x]) dfs2(y);
}

namespace DSU {
    int fa[MAXN];
    void init() {for (int i = 1; i <= n; i++) fa[i] = i;}
    int get(int x) {return x == fa[x] ? x : fa[x] = get(fa[x]);}
    bool merge(int x, int y) {
        x = get(x), y = get(y);
        if (x == y) return false;
        return fa[x] = y, true;
    }
}

bool Mst;
signed main() {
    n = read(), m = read();
    for (int i = 1; i <= m; i++) {
        int x = read(), y = read(), w = read();
        edge[i] = (Node){x, y, w}, e[x].pb(y), g[y].pb(x);
    }
    s = read(), k = read();
    for (int i = 1; i <= k; i++) q[i] = read();
    dfs1(s);
    for (int i = 1; i <= k; i++) dfs2(q[i]);
    LL sum = 0;
    for (int i = 1; i <= m; i++)
        if (vis1[edge[i].u] && vis2[edge[i].v]) e2[++c] = edge[i], sum += edge[i].w;
    sort(e2 + 1, e2 + c + 1, [](Node x, Node y) {return x.w > y.w;});
    DSU::init();
    for (int i = 2; i <= k; i++) DSU::merge(q[i], q[i - 1]);
    for (int i = 1; i <= c; i++)
        if (DSU::merge(e2[i].u, e2[i].v)) sum -= e2[i].w;
    printf("%lld\n", sum);
	return 0;
}