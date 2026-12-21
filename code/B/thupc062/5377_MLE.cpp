#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
const int N = 150005, mod = 1e9 + 7, base = 37;
int n, nn;
__gnu_pbds::gp_hash_table<int, int>q;
vector<int>G[N], h[N], g[31000005];
string s[N];
bool vis[31000005];

void bfs(int x) {
	vis[x] = 1;
	for (int y : g[x])
		if (!vis[y])
			bfs(y);
}

/*
4
abcd
cdxab
cdyab
cdzab
*/
int ch(int mid) {
	for (int i = 1; i <= nn; i++)
		g[i].clear(), vis[i] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j < (int)s[i].size(); j++) {
			if (j >= mid)
				g[G[i][j]].push_back(i);
			if ((int)s[i].size() - j >= mid)
				g[i].push_back(h[i][j]);
		}
	}
	int f = 0;
	bfs(1);
	for (int i = 1; i <= n; i++)
		if (!vis[i])
			return 0;
	for (int i = 1; i <= nn; i++)
		g[i].clear(), vis[i] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j < (int)s[i].size(); j++) {
			if (j >= mid)
				g[i].push_back(G[i][j]);
			if ((int)s[i].size() - j >= mid)
				g[h[i][j]].push_back(i);
		}
	}
	bfs(1);
	for (int i = 1; i <= n; i++)
		if (!vis[i])
			return 0;
	return 1;
}

signed main() {
	cin >> n;
	nn = n;
	int ma = 0;
	for (int i = 1; i <= n; i++)
		cin >> s[i], ma = max(ma, (int)s[i].size());
	for (int i = 1; i <= n; i++) {
		s[i] = " " + s[i];
		G[i].reserve(s[i].size() + 2);
		h[i].reserve(s[i].size() + 2);
		G[i][0] = 0;
		for (int j = 1; j < (int)s[i].size(); j++) {
			G[i][j] = (1LL * G[i][j - 1] * base + s[i][j] - 'a' + 1) % mod;
		}
		int w = 1;
		h[i][s[i].size()] = 0;
		for (int j = s[i].size() - 1; j >= 1; j--) {
			h[i][j] = (h[i][j + 1] + 1LL * w * (s[i][j] - 'a' + 1)) % mod;
			w = 1LL * w * base % mod;
		}
		for (int j = 1; j < (int)s[i].size(); j++) {
			int z = G[i][j];
			if (q.find(z) == q.end())
				q[z] = ++nn;
			G[i][j] = q[z];
			z = h[i][j];
			if (q.find(z) == q.end())
				q[z] = ++nn;
			h[i][j] = q[z];
		}
	}
	int l = 1, r = ma, ans = 0;
	while (l <= r) {
		int mid = (l + r) / 2;
		if (ch(mid))
			ans = mid, l = mid + 1;
		else
			r = mid - 1;
	}
	cout << ans;

}