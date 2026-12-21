#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

constexpr int N = 2005, mod = 1e9 + 7;

int n, k, inv[N], a[N], d[N], p[N], q[N], anc[N], nanc, cnt[N], ans, r, pw[N];
bool ok[N];
vector<int> to[N], v[N];

namespace K0
{
	template <typename _Tp1, typename _Tp2> inline void adt(_Tp1&x, const _Tp2&y) {(x += y) >= mod && (x -= mod);}
	int d[N],f[N];
	bool c[N];
	void dfs1(int u, int fa)
	{
		d[u] = d[fa] + 1;
		for (auto v : to[u]) if (v != fa) dfs1(v, u);
	}
	void dfs2(int u, int fa)
	{
		f[u] = 1;
		for (auto v : to[u]) if (v != fa)
		{
			dfs2(v, u);
			f[u] = (i64)f[u] * f[v] % mod;
		}
		if (c[u]) adt(f[u], f[u]);
	}
	void main()
	{
		int ans = 0;
		for (int i = 1; i <= n; ++i)
		{
			dfs1(i, 0);
			for (int j = 1; j <= n; ++j) c[j] = (i != j && a[j] - a[i] == d[j] - d[i]);
			dfs2(i, 0);
			adt(ans, f[i]);
		}
		cout << ans << '\n';
	}
}

void dfs(int u, int fa) {
	anc[++nanc] = u;
	for (int v : to[u]) {
		if (v == fa) {
			continue;
		}
		d[v] = d[u] + 1;
		dfs(v, u);
	}
	if (q[u] > q[r] && d[u] + k == a[u] - a[r]) {
		// cout << ":::: " << r << ' ' << u << endl;
		++ans;
		if (k % 2 == 0 && k < 0 && nanc + k / 2 + 1 > 0) {
			int t = anc[nanc + k / 2 + 1];
			++cnt[t];
		}
	}
	--nanc;
}

void dfs2(int u, int fa, int f) {
	int pro = 1, sum = 0;
	for (int v : to[u]) {
		if (v == fa) {
			continue;
		}
		pro = (i64)pro * (cnt[v] + 1) % mod;
		sum += cnt[v];
	}
	(ans += (i64)(f - 1) * (pro - 1)) %= mod;
	(ans += pro - 1 - sum) %= mod;
	for (int v : to[u]) {
		if (v == fa) {
			continue;
		}
		dfs2(v, u, (i64)f * pro % mod * inv[cnt[v] + 1] % mod);
	}
}

void solve() {
	cin >> n >> k, ans = n;
	inv[1] = 1;
	for (int i = 2; i <= n + 1; ++i) {
		inv[i] = (i64)(mod - mod / i) * inv[mod % i] % mod;
	}
	pw[0] = 1;
	for (int i = 1; i <= n; ++i) {
		pw[i] = (pw[i - 1] << 1) % mod;
	}
	for (int i = 1; i <= n; ++i) {
		to[i].clear();
		v[i].clear();
	}
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		to[u].emplace_back(v);
		to[v].emplace_back(u);
	}
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		p[i] = i;
	}
	if (k == 0) {
		return K0::main();
	}
	sort(p + 1, p + n + 1, [&](int x, int y) {
		return a[x] < a[y];
	});
	for (int i = 1; i <= n; ++i) {
		q[p[i]] = i;
	}
	for (r = 1; r <= n; ++r) {
		fill(cnt + 1, cnt + n + 1, 0);
		d[r] = 0;
		dfs(r, 0);
		dfs2(r, 0, 1);
		// cout << ":: " << r << ' ' << ans << endl;
	}
	cout << ans << endl;
}

int main() {
	int T;
	cin >> T;
	while (T--) {
		solve();
	}
	return 0;
}