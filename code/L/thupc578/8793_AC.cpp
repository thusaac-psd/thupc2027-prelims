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

const int N = 2000 + 5, P = 1e9 + 7;

void reduce(int &x) {
	if (x >= P) { x -= P; }
}

void reduce(int &x, ll y) {
	x = (x + y) % P;
}

int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) {
			res = 1LL * res * a % P;
		}
		a = 1LL * a * a % P;
		b >>= 1;
	}
	return res;
}

int n, k;

int nxt[N << 1], to[N << 1], hd[N], edc;

void adde(int x, int y) {
	++edc;
	nxt[edc] = hd[x];
	to[edc] = y;
	hd[x] = edc;
}

int inv[N], a[N];

int vis[N], num[N], ed[N], stk[N];

void init(int u, int fa, int dep, int p) {
	stk[dep] = u;
	int tg = a[p] + k;
	if (tg + dep == a[u] && (a[u] > a[p] || (a[u] == a[p] && u > p))) {
		vis[u] = 1;
		if (k < 0 && ~k & 1) {
			++num[stk[dep + k / 2 + 1]];
		}
	}
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		init(v, u, dep + 1, p);
	}
}

int res;

void calc(int u, int fa, int cur) {
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		reduce(res, 1LL * cur * num[v]);
		cur = 1LL * cur * (num[v] + 1) % P;
	}
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		calc(v, u, 1LL * cur * inv[num[v] + 1] % P);
	}
}

void sol1(int u, int fa, int dep, int p) {
	int tg = a[p] + k;
	if (a[u] == tg + dep && (a[u] > a[p] || (a[u] == a[p] && u > p))) {
		reduce(++res);
	}
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		sol1(v, u, dep + 1, p);
	}
}

void sol2(int u, int fa, int dep, int tg, int cur) {
	if (fa && a[u] == tg + dep) {
		reduce(res += cur);
		reduce(cur <<= 1);
	}
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		sol2(v, u, dep + 1, tg, cur);
	}
}

void solve() {
	cin >> n >> k;
	fill(hd + 1, hd + n + 1, 0), edc = 0;
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y;
		adde(x, y), adde(y, x);
	}
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; ++i) {
		inv[i] = qpow(i, P - 2);
	}
	res = 0;
	if (k > 0 || k & 1) {
		for (int i = 1; i <= n; ++i) {
			sol1(i, 0, 0, i);
			// cout << i << ' ' << res << '\n';
		}
		reduce(res += n);
	} else if (k == 0) {
		for (int i = 1; i <= n; ++i) {
			sol2(i, 0, 0, a[i], 1);
		}
		reduce(res += n);
	} else {
		for (int i = 1; i <= n; ++i) {
			fill(num + 1, num + n + 1, 0);
			fill(vis + 1, vis + n + 1, 0);
			init(i, 0, 0, i);
			calc(i, 0, 1);
		}
		reduce(res += n);
	}
	cout << res << '\n';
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