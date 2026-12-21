#include <bits/stdc++.h>
#include <cassert>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
#define scanf(...) assert(scanf(__VA_ARGS__))
using namespace std;

using ll = long long;
using ull = unsigned long long;
using i128 = __int128_t;

mt19937 rd(chrono::steady_clock().now().time_since_epoch().count());
mt19937_64 rdll(chrono::steady_clock().now().time_since_epoch().count());

const int N = 2e6 + 5;

int n;

int a[N];

int nxt[N << 1], to[N << 1], hd[N], edc;

void adde(int x, int y) {
	++edc;
	nxt[edc] = hd[x];
	to[edc] = y;
	hd[x] = edc;
}

ll res;

struct aux {
	ll sum;
	array<ll, 2> mx;
	aux() : sum(), mx{} {};
} g[N];

struct node {
	ll val, tg;
	node(ll val, ll tg) : val(val), tg(tg) {}
};

ll f[N];

void merge(aux &x, const node &y) {
	if (x.mx[0] < y.tg) {
		x.mx[1] = x.mx[0];
		x.mx[0] = y.tg;
	} else if (x.mx[1] < y.tg) {
		x.mx[1] = y.tg;
	}
	x.sum += y.val;
}

void del(aux &x, const node &y) {
	x.sum -= y.val;
	if (x.mx[0] == y.tg) {
		x.mx[0] = x.mx[1];
	}
}

ll get(aux &y) {
	return y.sum + y.mx[0];
}

void dfs(int u, int fa) {
	g[u] = aux();
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		merge(g[u], node(f[v], 1LL * max(a[v] - a[u], 0)));
	}
	merge(g[u], node(0, 1LL * -a[u]));
	f[u] = get(g[u]);
	// cout << u << ' ' << f[u] << '\n';
	return ;
}

void work(int u, int fa) {
	if (fa) {
		int ff;
		aux gf;
		ff = f[fa], gf = g[fa];
		del(gf, node(f[u], 1LL * max(a[u] - a[fa], 0)));
		ff = get(gf);
		merge(g[u], node(ff, 1LL * max(a[fa] - a[u], 0)));
		f[u] = get(g[u]);
	}
	res = min(res, f[u]);
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		work(v, u);
	}
}

void solve() {
	cin >> n;
	fill(hd + 1, hd + n + 1, 0), edc = 0;
	int mx = 0;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		mx = max(mx, a[i]);
	}
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y;
		adde(x, y), adde(y, x);
	}
	res = INF_LL;
	dfs(1, 0);
	work(1, 0);
	// for (int i = 1; i <= n; ++i) {
	// 	dfs(i, 0);
	// 	res = min(res, f[i]);
	// }
	cout << res + mx << '\n';
}

int main() {
#ifdef LOCAL
	assert(freopen("test.in", "r", stdin));
	assert(freopen("test.out", "w", stdout));
#endif

	cin.tie(0)->sync_with_stdio(0);

	int T;
	cin >> T;
	while (T--) {
		solve();
	}

	return 0;
}