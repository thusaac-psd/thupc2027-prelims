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

void merge(pair<ll, ll> &p, ll x) {
	if (x > p.first) {
		p.second = p.first;
		p.first = x;
	} else if (x > p.second) {
		p.second = x;
	}
}

pair<ll, ll> dfs(int u, int fa) {
	pair<ll, ll> res;
	res.first = res.second = abs(a[u]);
	for (int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == fa) {
			continue;
		}
		auto [p, q] = dfs(v, u);
		merge(res, p + abs(a[u] - a[v])), merge(res, q - abs(a[u] - a[v]));
	}
	return res;
}

void solve() {
	cin >> n;
	fill(hd + 1, hd + n + 1, 0), edc = 0;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y;
		adde(x, y), adde(y, x);
	}
	auto [p, q] = dfs(1, 0);
	cout << (p + q) / 2 << '\n';
}

int main() {
#ifdef LOCAL
	assert(freopen("test.in", "r", stdin));
	assert(freopen("test.ans", "w", stdout));
#endif

	cin.tie(0)->sync_with_stdio(0);

	int T;
	cin >> T;
	while (T--) {
		solve();
	}

	return 0;
}