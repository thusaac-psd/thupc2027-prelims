#include <bits/stdc++.h>
using namespace std;

#define int long long

#define file(name) assert(freopen(#name".in", "r", stdin)), assert(freopen(#name".out", "w", stdout))
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 2e6 + 5;

int tt, n, a[N], f[N], ans;
vector<int> G[N];

void dfs(int x, int fa) {
	f[x] = abs(a[x]), ans = max(ans, 2 * f[x]);
	for(int v : G[x]) {
		if(v == fa) continue;
		dfs(v, x);
		int w = f[v] + abs(a[x] - a[v]);
		ans = max(ans, f[x] + w);
		f[x] = max(f[x], w);
	}
}

void solve() {
	cin >> n;
	_f(i, 1, n) cin >> a[i], G[i].clear();
	ans = 0;
	_f(i, 1, n - 1) {
		int u, v; cin >> u >> v;
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	dfs(1, 0);
	cout << ans / 2<< '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
	cin >> tt;
	while(tt--)
    solve();
    return 0;
}