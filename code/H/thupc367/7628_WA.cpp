#include <bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using i64 = long long;
// using pii = pair<i64, i64>;

const int N = 2E6 + 10;

int n;
int a[N];
std::vector<int> tree[N];
array<i64, 3> dp[N];
int dct[N], sum[N], m;

void dfs(int u, int fa) {
	for (int v : tree[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
	dct[0] = 0, dct[1] = max(0, a[u]), m = 2;
	for (int v : tree[u]) {
		if (v == fa) continue;
		auto [l, r, s] = dp[v];
		int x = l, y = l - a[v] + a[u];
		if (y > 0) dct[m ++ ] = min(x, y);
		dct[m ++ ] = max(x, y) + r - l;
	}
	sort(dct, dct + m);
	m = unique(dct, dct + m) - dct;

	i64 tot = -a[u];
	memset(sum, 0, 4 * m);
	sum[0] += 2;
	for (int v : tree[u]) {
		if (v == fa) continue;
		auto [l, r, s] = dp[v];
		tot += s - min(l - a[v], -(i64)a[u]);
		i64 x = l, y = l - a[v] + a[u];
		if (y > 0) {
			int p = lower_bound(dct, dct + m, min(x, y)) - dct;
			sum[0] -= 2, sum[p] += 2, sum[p] --;
		} else sum[0] --;
		int q = lower_bound(dct, dct + m, max(x, y) + r - l) - dct;
		sum[q] ++;
	}
	for (int i = 1; i < m; i ++) sum[i] += sum[i - 1];

	i64 vdp = tot;
	for (int i = 0; i < m; i ++)
		if (sum[i] > 0 && dct[i] >= max(0, a[u])) {
			dp[u][0] = dp[u][1] = dct[i], dp[u][2] = vdp;
			for (int j = i; sum[j] == 1; j ++)
				dp[u][1] = dct[j + 1];
			break;
		} else vdp += (dct[i + 1] - dct[i]) * sum[i];
}

void solve() {
	cin >> n;

	for (int i = 1; i <= n; i ++)
		cin >> a[i], tree[i].clear();

	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		tree[u].emplace_back(v);
		tree[v].emplace_back(u);
	}

	dfs(1, -1);

	cout << dp[1][2] << '\n';
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);

	int T;
	cin >> T;

	while (T -- ) solve();

	return 0;
}
/*
6
2 0 -1 -3 -5 -1 
1 2
2 3
3 4
2 5
4 6

5
4 -5 5 -2 -5 
1 2
1 3
3 4
1 5
*/