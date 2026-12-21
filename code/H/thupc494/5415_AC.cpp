#include <bits/stdc++.h>

using namespace std;

using i64 = long long;

const i64 inf = 1e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int T, n;
	cin >> T;
	
	while (T--) {
		cin >> n;
		vector<int> a(n);
		for (int i = 0; i < n; i++) cin >> a[i];
		
		vector<vector<int>> e(n);
		for (int i = 0, u, v; i < n - 1; i++) {
			cin >> u >> v;
			u--, v--;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		
		vector<array<array<i64, 3>, 3>> f(n);
		
		auto dfs = [&](auto&& self, int u, int fa) -> void {
			f[u].fill({-inf, -inf, -inf});
			f[u][0][0] = -a[u];
			f[u][1][1] = 0;
			f[u][2][2] = a[u];
			for (int v : e[u]) {
				if (v == fa) continue;
				self(self, v, u);
				array<array<i64, 3>, 3> tmp;
				tmp.fill({-inf, -inf, -inf});
				for (int x1 = 0; x1 <= 2; x1++)
					for (int y1 = x1; y1 <= 2; y1++)
						for (int x2 = 0; x2 <= 2; x2++)
							for (int y2 = x2; y2 <= 2; y2++) {
								int nx = x1 + min(x2, 1) - 1;
								int ny = y1 + max(y2, 1) - 1;
								if (nx >= 0 && ny <= 2) {
									tmp[nx][ny] = max(tmp[nx][ny], f[u][x1][y1] + f[v][x2][y2]);
								} 
							}
				f[u] = move(tmp);
			}
//			for (int x = 0; x <= 2; x++)
//				for (int y = x; y <= 2; y++)
//					cerr << "f[" << u + 1 << "][" << x - 1 << "][" << y - 1 << "]=" << f[u][x][y] << '\n';
		}; 
		
		dfs(dfs, 0, -1);
		i64 ans = -inf;
		for (int x = 0; x <= 2; x++)
			for (int y = x; y <= 2; y++) {
				ans = max(ans, f[0][x][y]);
			}
		cout << ans << '\n';
	}
	return 0;
}