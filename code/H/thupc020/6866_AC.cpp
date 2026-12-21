#include <bits/stdc++.h> 
using namespace std;
#define int long long 
const int inf = 1e18;
int n,a[2000005],dp[2000005][2][2],f[3][3],h[3][3];
vector<int> g[2000005];
void dfs(int u,int fa)
{
    for (int v : g[u]) 
	{
		if (v != fa) dfs(v,u);
	}
    for (int i = 0;i < 3;i++)
	{
		for (int j = 0;j < 3;j++) f[i][j] = -inf;
	}
    f[0][0] = 0;
    for (int v : g[u]) 
	{
		if (v != fa)
		{
			for (int i = 0;i < 3;i++)
			{
				for (int j = 0;j < 3;j++) h[i][j] = -inf;
			}	
			for (int cu = 0;cu < 3;cu++)
			{
				for (int cl = 0;cl < 3;cl++)
				{
					if (f[cu][cl] == -inf) continue;
					for (int uc = 0;uc < 2;uc++)
					{
						for (int lc = 0;lc < 2;lc++)
						{
							if (dp[v][uc][lc] == -inf) continue;
							int nu = cu + uc,nl = cl + lc;
							if (nu + nl >= 3) continue;
							h[nu][nl] = max(h[nu][nl],f[cu][cl] + dp[v][uc][lc]);
						}
					}
				}
			}
			for (int i = 0;i < 3;i++)
			{
				for (int j = 0;j < 3;j++) f[i][j] = h[i][j];
			}
		}
	}
	for (int cu = 0;cu < 3;cu++)
	{
		for (int cl = 0;cl < 3;cl++)
		{
			if (f[cu][cl] == -inf) continue;
			for (int p = -1;p <= 1;p++)
			{
				if (p < cl - 1 || p > 1 - cu) continue;
				int su = (p + cu >= 1),sl = (p - cl <= -1);
				dp[u][su][sl] = max(dp[u][su][sl],f[cu][cl] + 1ll * a[u] * p);
			}
		}
	}
}
void solve()
{
	cin >> n;
	for (int i = 1;i <= n;i++) g[i].clear();
	for (int i = 1;i <= n;i++)
	{
		dp[i][0][0] = dp[i][0][1] = dp[i][1][0] = dp[i][1][1] = -inf;
	}
	for (int i = 1;i <= n;i++) cin >> a[i];
	for (int i = 1,u,v;i < n;i++) 
	{
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	int ans = max({dp[1][0][0],dp[1][0][1],dp[1][1][0],dp[1][1][1]});
	cout << ans << '\n';
}
signed main()
{
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}