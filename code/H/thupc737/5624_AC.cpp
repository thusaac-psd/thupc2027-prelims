#include <bits/stdc++.h>
using namespace std;

#define EOL '\n'
#define int long long
#define double long double
#define sqrt sqrtl

struct Graph
{
	int to[4000010], wei[4000010], nxt[4000010], pos[2000010], tot;
	Graph(): tot(0) {}
	void resize(int n)
	{
		tot = 0;
		fill(pos + 1, pos + n + 1, 0);
	}
	void AddEdge(int u, int v, int w)
	{
		++tot;
		to[tot] = v;
		wei[tot] = w;
		nxt[tot] = pos[u];
		pos[u] = tot;
	}
	void NewEdge(int u, int v, int w)
	{
		AddEdge(u, v, w);
		AddEdge(v, u, w);
	}
};

int a[2000010], dp[2000010][2];
Graph G;

int dfs(int u, int pa)
{
	dp[u][0] = dp[u][1] = abs(a[u]);
	int res = 0;
	for (int eid = G.pos[u]; eid; eid = G.nxt[eid])
	{
		int v = G.to[eid], w = G.wei[eid];
		if (v == pa)
		{
			continue;
		}
		res = max(res, dfs(v, u));
		if (dp[u][0] < dp[v][0] + w)
		{
			dp[u][1] = dp[u][0];
			dp[u][0] = dp[v][0] + w;
		}
		else if (dp[u][1] < dp[v][0] + w)
		{
			dp[u][1] = dp[v][0] + w;
		}
	}
	return max(res, dp[u][0] + dp[u][1]);
}

void solve()
{
	int n;
	cin >> n;
	for (int i = 1; i <= n; ++i)
	{
		cin >> a[i];
	}
	G.resize(n);
	for (int i = 1; i < n; ++i)
	{
		int u, v;
		cin >> u >> v;
		G.NewEdge(u, v, abs(a[u] - a[v]));
	}
	cout << (dfs(1, 0) >> 1) << EOL;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int T;
	cin >> T;
	while (T--)
	{
		solve();
	}
	return 0;
}