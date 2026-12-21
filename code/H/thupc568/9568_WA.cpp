#include <iostream>
#include <vector>
#include <queue>
#define ll long long
using namespace std;
const int N = 2e6 + 10;
int T;
int n;
ll a[N];
vector <int> s[N];
ll f[N][2], ans;
void dfs(int u, int fa)
{
	ll sum1 = 0, sum2 = 0;
	for (int v : s[u])
	{
		if (fa == v) continue;
		dfs(v, u);
		sum1 = max(sum1, f[v][0]);
		sum2 = max(sum2, f[v][1]);
	}
	if (a[u] > 0)
	{
		ans += sum1;
		f[u][0] = 0;
		f[u][1] = max(a[u], sum2);
	}
	else if (a[u] < 0)
	{
		ans += sum2;
		f[u][0] = max(-a[u], sum1);
		f[u][1] = 0;
	}
	else
	{
		if (sum1 > sum2)
		{
			ans += sum1;
			f[u][0] = sum1 - sum2;
			f[u][1] = 0;
		}
		else
		{
			ans += sum2;
			f[u][0] = 0;
			f[u][1] = sum2 - sum1;
		}
	}
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while (T --)
	{
		cin >> n;
		for (int i = 1; i <= n; i ++) cin >> a[i];
		for (int i = 1; i < n; i ++)
		{
			int u, v;
			cin >> u >> v;
			s[u].push_back(v);
			s[v].push_back(u);
		}
		ans = 0;
		dfs(1, 0);
		cout << ans + f[1][0] + f[1][1] << '\n';
		for (int i = 1; i <= n; i ++)
		{
			s[i].clear();
			f[i][0] = f[i][1] = 0ll;
		}
	}
	return 0;
}