#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

// #define ls (i << 1)
// #define rs (i << 1 | 1)


const int N = 2e6 + 7;

int n;

ll ans;

ll a[N];

vector<int> G[N];

ll f[N];
ll g[N];

void dfs(int u, int fa)
{
	ll Max1, Max2;
	Max1 = Max2 = -1e18;

	for(int v : G[u])
	{
		if(v == fa)continue;

		dfs(v, u);

		ll d[2];
		d[0] = f[v];
		d[1] = g[v] - a[u];

		for(ll k : d)
		{
			if(k > Max1)Max2 = Max1, Max1 = k;
			else if(k > Max2)Max2 = k;
		}
	}

	ll Min = max(0ll, -a[u]);
	
	ll k = max(Min, Max2);
	ll x = k + a[u];

	f[u] = k;
	g[u] = x;

	for(int v : G[u])
	{
		if(v == fa)continue;

		ans += max(0ll, f[v] - k) + max(0ll, g[v] - x);
	}
}

void Sol()
{
	cin >> n;

	for(int i(1); i <= n; ++i)
		G[i].clear(), f[i] = g[i] = 0;

	ans = 0;

	for(int i(1); i <= n; ++i)
		cin >> a[i];


	for(int i(1); i < n; ++i)
	{
		int u, v;
		cin >> u >> v;

		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	
	dfs(1, 0);

	cout << ans + f[1] + g[1] << '\n';
}


int main()
{
	cin.tie(0) -> ios::sync_with_stdio(false);


	int T = 1;
	cin >> T;

	while(T--)Sol();

	return 0;
}