#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2005, mod = 1e9 + 7;
int a[N], er[N], d[N][N], vis[N], q[N], de[N], f[N], inv[N];
vector<int>g[N];
unordered_map<int, vector<int>>qq;
unordered_map<int, int>s, ss;

struct tree {
	int ls, rs, sum;
} t[N * 40];
int cnt;

int add(int d, int l, int r, int k, int z) {
	if (!z)
		return d;
	if (!d)
		d = ++cnt, t[d].ls = t[d].rs = t[d].sum = 0;
	if (l == r) {
		t[d].sum = (t[d].sum + z) % mod;
		return d;
	}
	int mid = (l + r) / 2;
	if (k <= mid)
		t[d].ls = add(t[d].ls, l, mid, k, z);
	else
		t[d].rs = add(t[d].rs, mid + 1, r, k, z);
	t[d].sum = (t[t[d].ls].sum + t[t[d].rs].sum) % mod;
	return d;
}

int ask(int d, int l, int r, int ll, int rr) {
	if (!d || ll > rr || rr < l || ll > r)
		return 0;
	if (ll <= l && r <= rr)
		return t[d].sum;
	int mid = (l + r) / 2;
	return (ask(t[d].ls, l, mid, ll, rr) + ask(t[d].rs, mid + 1, r, ll, rr)) % mod;
}

int he(int x, int y, int l, int r) {
	if (!x || !y)
		return x + y;
	if (l == r) {
		t[x].sum = (t[x].sum + t[y].sum) % mod;
		return x;
	}
	int mid = (l + r) / 2;
	t[x].ls = he(t[x].ls, t[y].ls, l, mid), t[x].rs = he(t[x].rs, t[y].rs, mid + 1, r);
	t[x].sum = (t[t[x].ls].sum + t[t[x].rs].sum) % mod;
	return x;
}

int qpow(int a, int b) {
	int ans = 1;
	while (b) {
		if (b % 2)
			ans = 1LL * ans * a % mod;
		a = 1LL * a * a % mod;
		b /= 2;
	}
	return ans;
}

void bfs(int x, int s) {
	vis[x] = 1;
	for (int y : g[x]) {
		if (!vis[y]) {
			vis[y] = 1;
			d[s][y] = d[s][x] + 1;
			bfs(y, s);
		}
	}
}
int ans;

void bfs1(int x, int fa, int s) {
	if (x == s)
		ans++, ans %= mod;
	else if (q[x] >= 2 && a[x] - de[x] == a[s])
		ans += er[q[x] - 2], ans %= mod;
	for (int y : g[x]) {
		if (y == fa)
			continue;
		de[y] = de[x] + 1;
		q[y] = q[x] + (a[y] - de[y] == a[s]);
		bfs1(y, x, s);
	}
}
int k, S, n;

int dfs(int x, int fa, int dee) {
	vector<pair<int, int>>w;
	w.reserve(g[x].size());
	int cnt = 1, sum = 0, rt = 0;
	for (int y : g[x]) {
		if (y == fa)
			continue;
		int z = dfs(y, x, dee + 1);
		int z1 = 0, z2 = 0;
		if (dee + k < n)
			z1 = ask(z, 0, n - 1, dee + k, dee + k), z2 = ask(z, 0, n - 1, dee + k + 1, n - 1);
		w.push_back({z1, z2});
		cnt = 1LL * cnt * (z1 + 1) % mod, sum = (sum + z1) % mod;
		rt = he(rt, z, 0, n - 1);
	}
	if (dee + k < n) {
		int zz = (cnt - 1 - sum + mod) % mod;
		for (auto x : w) {
			int zzz = 1LL * cnt * inv[x.first + 1] % mod - 1;
			zz += 1LL * x.second * zzz % mod;
			zz = (zz % mod + mod) % mod;
		}
		rt = add(rt, 0, n - 1, dee + k, zz);
	}
	int f1 = 0;
	if (a[x] > a[S] || (a[x] == a[S] && x > S))
		f1 = 1;
	int f2 = 0;
	if (x != S && f1 && a[x] - a[S] == dee - 2 * k)
		f2 = 1;
	if (f2)
		rt = add(rt, 0, n - 1, dee, 1);
	return rt;
}

signed main() {
	er[0] = inv[0] = 1;
	for (int i = 1; i < N; i++)
		er[i] = 1LL * er[i - 1] * 2 % mod, inv[i] = qpow(i, mod - 2);
	int tt;
	cin >> tt;
	while (tt--) {
		cin >> n >> k;
		for (int i = 1; i <= n; i++)
			g[i].clear();
		for (int i = 1; i < n; i++) {
			int x, y;
			cin >> x >> y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		for (int i = 1; i <= n; i++)
			cin >> a[i];
		for (int i = 1; i <= n; i++) {
			d[i][i] = 0;
			for (int j = 1; j <= n; j++)
				vis[j] = 0;
			bfs(i, i);
		}
		if (k > 0 || (abs(k) % 2 == 1)) {
			int ans = n;
			for (int i = 1; i <= n; i++)
				for (int j = i + 1; j <= n; j++)
					if (abs(a[i] - a[j]) == d[i][j] + k)
						ans++;
			cout << ans << "\n";
		} else if (k == 0) {
			ans = 0;
			for (int i = 1; i <= n; i++) {
				de[i] = 0, q[i] = 1;
				bfs1(i, 0, i);
			}
			cout << ans << "\n";
		} else {
			ans = n;
			k = (-k) / 2;
			for (int i = 1; i <= n; i++) {
				S = i;
				cnt = 0;
				int rt = dfs(i, 0, 0);
				ans = (ans + t[rt].sum) % mod;
			}
			cout << ans << "\n";
		}
	}
}