#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2000010;
int n;
int a[N];
vector<int> v[N];
int b[N], c[N];
int f[N][2];

void dfs(int u, int pre) {
	int mx = 0, mx2 = 0, m = 0;
	for (auto i : v[u])
		if (i != pre) {
			dfs(i, u);
			if (f[i][0] >= mx)
				mx2 = mx, mx = f[i][0];
			else if (f[i][0] >= mx2)
				mx2 = f[i][0];
			m = max(m, f[i][1]);
		}
	int cha1 = b[u] - b[pre], cha2 = c[u] - c[pre];
	f[u][0] = max(cha1 + mx, cha2 + mx), f[u][1] = max(cha1 + cha2 + m, cha1 + cha2 + mx + mx2);
}

namespace Cute_wsx {
	signed main() {
		ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
		int t;
		cin >> t;
		while (t--) {
			cin >> n;
			for (int i = 1; i <= n; i++)
				cin >> a[i], b[i] = max(0ll, -a[i]), c[i] = max(0ll, a[i]);
			for (int i = 1; i <= n; i++)
				v[i].clear();
			for (int i = 1; i < n; i++) {
				int x, y;
				cin >> x >> y;
				v[x].push_back(y), v[y].push_back(x);
			}
			dfs(1, 0);
			cout << max(f[1][0], f[1][1]) << endl;
		}
		return 0;
	}
}

signed main() {
	return Cute_wsx::main();
}
//暴力写完也要对拍！
//TLE?极限数据？
//MLE?Memory Limit=?
//RE?
//WA?
