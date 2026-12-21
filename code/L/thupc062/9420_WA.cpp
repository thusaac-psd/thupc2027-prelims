#include <bits/stdc++.h>
using namespace std;
const int N = 2005, mod = 1e9 + 7;
int a[N], er[N], d[N][N], vis[N], q[N], de[N], f[N];
vector<int>g[N];
unordered_map<int, vector<int>>qq;
unordered_map<int, int>s, ss;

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
	else if (q[x] >= 2)
		ans += er[q[x] - 2], ans %= mod;
	for (int y : g[x]) {
		if (y == fa)
			continue;
		de[y] = de[x] + 1;
		q[y] = q[x] + (a[y] - de[y] == a[s]);
		bfs1(y, x, s);
	}
}

void bfs2(int x, int s) {
	f[x] = s;
	vis[x] = 1;
	for (int y : g[x]) {
		if (vis[y])
			continue;
		bfs2(y, s);
	}
}

signed main() {
	er[0] = 1;
	for (int i = 1; i < N; i++)
		er[i] = 1LL * er[i - 1] * 2 % mod;
	int t;
	cin >> t;
	while (t--) {
		int n, k;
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
				for (int j = 1; j <= n; j++)
					vis[j] = 0;
				vis[i] = 1;
				for (int x : g[i])
					bfs2(x, x);
				qq.clear();
				for (int j = 1; j <= n; j++)
					if (j != i)
						qq[a[j] - d[i][j]].push_back(j);
				for (auto z : qq) {
					s.clear(), ss.clear();
					for (int x : z.second) {
						if (d[i][x] == k)
							s[f[x]]++;
						else if (d[i][x] > k)
							ss[f[x]]++;
					}
					int cnt = s.size();
					ans += max(0, er[cnt] - cnt - 1), ans %= mod;
					for (auto x : ss) {
						int fr = x.first, tot = x.second;
						int xu = cnt - (s.count(fr));
						ans += 1LL * tot * (er[xu] - 1) % mod, ans %= mod;
					}
				}
			}
			cout << ans << "\n";
		}
	}
}