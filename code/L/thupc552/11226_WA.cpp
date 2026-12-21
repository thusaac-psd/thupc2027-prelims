#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstring>
#include <vector>
#include <algorithm>
#define eb emplace_back
using namespace std;
using LL = long long;
using LDB = long double;
constexpr int N = 2005, mod = (int)1e9 + 7;
constexpr LL NINFLL = 0xc0c0c0c0c0c0c0c0LL;
constexpr void Add(int &x, int y) { if ((x += y) >= mod) x -= mod; }

int n, K, rt, ord[N];
vector<int> e[N];
int a[N], fa[N], d[N], seq[N], f[N];
int lca[N][N];

void dfs1(int x, int par, int dep) {
	d[x] = dep, fa[x] = par;
	for (int y : e[x]) if (y != par) {
		d[y] = d[x] + 1;
		dfs1(y, x, dep + 1);
	}
}

int flca(int x, int y) {
	// cerr << x << " " << y << "\n";
	assert(x && y);
	if (lca[x][y]) return lca[x][y];
	if (d[y] > d[x]) return lca[x][y] = flca(x, fa[y]);
	return lca[x][y] = flca(fa[x], y);
}

int rlca(int r, int x, int y) {
	return lca[r][x] ^ lca[r][y] ^ lca[x][y];
}

void Main() {
	cin >> n >> K;
	for (int x = 1; x <= n; ++x) {
		e[x].clear();
		memset(lca[x], 0, (n + 2) << 2);
		lca[x][x] = x;
	}
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y, e[x].eb(y), e[y].eb(x);
	}
	
	dfs1(1, 0, 0);
	for (int x = 1; x <= n; ++x) {
		for (int y = 1; y <= n; ++y) {
			flca(x, y);
		}
	}

	for (int x = 1; x <= n; ++x) {
		cin >> a[x], ord[x] = x;
	}
	sort(ord + 1, ord + n + 1, [&](int s, int t) {
		return a[s] < a[t];
	});
	
	
	int res = n;
	for (int rk = 1; rk <= n; ++rk) {
		int rt = ord[rk];
		dfs1(rt, 0, 0);

		int sz = 0;
		for (int rky = rk + 1; rky <= n; ++rky) {
			int y = ord[rky];
			if (a[y] != a[rt] + d[y] + K) {
				continue;
			}
			f[sz] = 1;
			if (K <= 0 && !(K & 1)) {
				int D = -K / 2;
				for (int i = 0; i < sz; ++i) {
					if (d[seq[i]] == d[rlca(rt, seq[i], y)] + D) {
						Add(f[sz], f[i]);
					}
				}
			}
			Add(res, f[sz]);
			seq[sz++] = y;
		}
	}

	cout << res << "\n";
}

int main() {
	cin.tie(0)->sync_with_stdio(false);
	cout << setprecision(12) << fixed;
	int t = 1;
	cin >> t;
	while (t--) Main();
	return 0;
}