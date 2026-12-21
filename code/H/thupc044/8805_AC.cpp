#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using i128 = __int128;
using ui = unsigned int;
using ull = unsigned long long;
using u128 = unsigned __int128;
using ld = long double;
using pii = pair<int, int>;
const int MAXN = 2e6 + 5;

template<typename T> T lowbit(T x) { return x & -x; }
template<typename T> void chkMin(T &x, T y) { x = y < x ? y : x; }
template<typename T> void chkMax(T &x, T y) { x = x < y ? y : x; }
constexpr int lg2(ui x) { return 31 ^ __builtin_clz(x); }
constexpr int lg2(ull x) { return 63 ^ __builtin_clzll(x); }

int tc, n, a[MAXN];
ll f[MAXN], g[MAXN];
vector<int> T[MAXN];

void dfs(int u, int fu) {
	f[u] = g[u] = 0;

	auto upd = [&](ll val) {
		if (val >= f[u]) {
			g[u] = f[u];
			f[u] = val;
		} else {
			chkMax(g[u], val);
		}
	};

	for (int v : T[u]) {
		if (v == fu) continue;
		dfs(v, u);
		auto [x, y] = minmax({max(a[v], 0) - max(a[u], 0), max(-a[v], 0) - max(-a[u], 0)});
		upd(f[v] + y);
		upd(g[v] + x);
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> tc;
	while (tc--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= n; ++i) T[i].clear();
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			T[u].emplace_back(v);
			T[v].emplace_back(u);
		}

		dfs(1, 0);
		cout << abs(a[1]) + f[1] + g[1] << '\n';
	}
	
	return 0;
}