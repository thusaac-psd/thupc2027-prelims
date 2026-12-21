// #define Redshift_Debug
#ifdef Redshift_Debug
#define debug(...) fprintf(stderr, __VA_ARGS__)
#include <chrono>
#else
#define debug(...)
#endif
#include <iostream>
#include <random>
#include <vector>
using namespace std;
const int N = 2e6 + 10;
int n;
using ll = long long;
ll a[N], dp[N][2], res, ret;
vector<int> road[N];
random_device rd;
mt19937 mt(rd());
const ll linf = 1e18;
void dfs(int x, int f)
{
	for (auto &i : road[x])
	{
		if (i == f)
			continue;
		dfs(i, x);
	}
	a[x] -= a[f];
}
// 114514 003403 0023-2 0012--1
void dfs2(int x, int f)
{
	dp[x][0] = dp[x][1] = 0;
	if (a[x] < 0)
		dp[x][0] = -a[x];
	else
		dp[x][1] = a[x];
	ll mx = 0, tmx = 0;
	for (auto &i : road[x])
	{
		if (i == f)
			continue;
		dfs2(i, x);
		dp[i][0] -= min(dp[i][0], dp[x][0]);
		dp[i][1] -= min(dp[i][1], dp[x][1]);
		if (dp[i][0] > mx)
			tmx = mx, mx = dp[i][0];
		else if (dp[i][0] > tmx)
			tmx = dp[i][0];
		if (dp[i][1] > mx)
			tmx = mx, mx = dp[i][1];
		else if (dp[i][1] > tmx)
			tmx = dp[i][1];
	}
	dp[x][0] += tmx, dp[x][1] += tmx;
	for (auto &i : road[x])
	{
		if (i == f)
			continue;
		dp[i][0] -= min(dp[i][0], tmx);
		dp[i][1] -= min(dp[i][1], tmx);
	}
}
void init_global()
{
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
}
void init_local()
{
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> a[i], road[i].clear();
	for (int i = 1, x, y; i < n; i++)
	{
		cin >> x >> y;
		road[x].emplace_back(y);
		road[y].emplace_back(x);
	}
}
void run()
{
	ret = linf;
	// dfs(1, 0);
	for (int t = 1; t <= 100; t++)
	{
		res = 0;
		dfs2(mt() % n + 1, 0);
		for (int i = 1; i <= n; i++)
		{
			// cout << dp[i][0] << ' ' << dp[i][1] << '\n';
			res += dp[i][0] + dp[i][1];
		}
		ret = min(ret, res);
	}
	cout << ret << '\n';
}
int main()
{
#ifdef Redshift_Debug
	auto st = chrono::high_resolution_clock::now();
#endif
	int T = 1;
	init_global();
	cin >> T;
	while (T--)
	{
		init_local();
		run();
	}
#ifdef Redshift_Debug
	auto ed = chrono::high_resolution_clock::now();
	fprintf(stderr, "%.9lf\n", (ed - st).count() / 1e9);
#endif
}