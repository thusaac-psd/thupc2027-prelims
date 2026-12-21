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

const int N = 6e5 + 5;

int n, m;

int s, l;

array<int, 3> a[N];

vector<int> vc[N], vr[N];

int vs[N], vt[N];

void bfs(int x, vector<int> *vec, int *vis) {
	queue<int> qu;
	vis[x] = 1;
	qu.push(x);
	while (!qu.empty()) {
		int u = qu.front(); qu.pop();
		for (int v : vec[u]) {
			if (vis[v]) {
				continue;
			}
			vis[v] = 1;
			qu.push(v);
		}
	}
}

int fa[N];

int find(int x) {
	return (fa[x] == x ? x : fa[x] = find(fa[x]));
}

int main() {
#ifdef LOCAL
	assert(freopen("test.in", "r", stdin));
	assert(freopen("test.out", "w", stdout));
#endif
	
	cin.tie(0)->sync_with_stdio(0);

	cin >> n >> m;
	for (int i = 1; i <= m; ++i) {
		cin >> a[i][1] >> a[i][2] >> a[i][0];
	}
	cin >> s >> l;
	for (int i = 1, x; i <= l; ++i) {
		cin >> x;
		a[++m] = {INF, x, n + 1};
	}

	for (int i = 1; i <= m; ++i) {
		vc[a[i][1]].push_back(a[i][2]);
		vr[a[i][2]].push_back(a[i][1]);
	}

	bfs(s, vc, vs);
	bfs(n + 1, vr, vt);

	sort(a + 1, a + m + 1, greater<array<int, 3>>());
	iota(fa + 1, fa + n + 2, 1);
	ll res = 0;
	for (int i = 1; i <= m; ++i) {
		auto [w, u, v] = a[i];
		if (!vs[u] || !vs[v] || !vt[u] || !vt[v]) {
			continue;
		}
		if (find(u) == find(v)) {
			res += w;
		} else {
			fa[find(u)] = find(v);
		}
	}
	cout << res << '\n';

	return 0;
}