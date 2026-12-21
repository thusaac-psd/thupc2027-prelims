#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e6 + 10;
int T, n, a[N], dp[N][2];
vector < int > g[N];
inline void dfs(int x, int fath)
{
	dp[x][0] = dp[x][1] = max(0ll, -a[x]);
	for (auto y : g[x])
	{
		if (!(y ^ fath)) continue;
		dfs(y, x);
		if (dp[y][0] + max(0ll, a[y] - a[x]) > dp[x][0])
		{
			swap(dp[x][0], dp[x][1]);
			dp[x][0] = dp[y][0] + max(0ll, a[y] - a[x]);
		}
		else if (dp[y][0] + max(0ll, a[y] - a[x]) > dp[x][1])
		{
			dp[x][1] = dp[y][0] + max(0ll, a[y] - a[x]);
		}
		if (dp[y][1] + min(0ll, a[y] - a[x]) > dp[x][0])
		{
			swap(dp[x][0], dp[x][1]);
			dp[x][0] = dp[y][1] + min(0ll, a[y] - a[x]);
		}
		else if (dp[y][1] + min(0ll, a[y] - a[x]) > dp[x][1])
		{
			dp[x][1] = dp[y][1] + min(0ll, a[y] - a[x]);
		}
	}
}
inline void solve()
{
	cin >> n;
	for (register int i = 1;i <= n; ++ i) cin >> a[i], g[i].clear();
	for (register int i = 1, x, y;i < n; ++ i)
	{
		cin >> x >> y;
		g[x].push_back(y), g[y].push_back(x);
	}
	dfs(1, 0);
	cout << a[1] + dp[1][0] + dp[1][1] << "\n";
}
signed main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> T;
	while (T --)
	{
		solve();
	}
	return 0;
}