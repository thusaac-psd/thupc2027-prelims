#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll T, n, a[2000005], u, v;
vector<ll> e[2000005];
ll pa[2000005];
ll A[2000005], B[2000005], dA[2000005], dB[2000005];
void dfs1(ll u, ll fa)
{
	pa[u] = fa;
	for (int i = 0; i < e[u].size(); i++)
	{
		ll v = e[u][i];
		if (v == fa) continue;
		dfs1(v, u);
	}
}
ll f[200005][2], h[200005][2];
void dfs2(ll u, ll fa)
{
	h[u][0] = h[u][1] = 0;
	for (int i = 0; i < e[u].size(); i++)
	{
		ll v = e[u][i];
		if (v == fa) continue;
		dfs2(v, u);
		ll tmp = f[v][0];
		if (tmp > h[u][0]) swap(tmp, h[u][0]);
		if (tmp > h[u][1]) swap(tmp, h[u][1]);
		tmp = f[v][1];
		if (tmp > h[u][0]) swap(tmp, h[u][0]);
		if (tmp > h[u][1]) swap(tmp, h[u][1]);
	}
	ll p1 = min(max(0ll, dA[u]), max(0ll, dB[u])), p2 = max(max(0ll, dA[u]), max(0ll, dB[u]));
	f[u][0] = f[u][1] = 0; 
	f[u][0] = max(f[u][0], h[u][0] + p2);
	f[u][1] = max(f[u][1], h[u][1] + p1);
}
int main()
{
	scanf("%lld", &T);
	while (T--)
	{
		scanf("%lld", &n);
		for (int i = 1; i <= n; i++)
		{
			scanf("%lld", &a[i]);
			e[i].clear();
		}
		for (int i = 1; i <= n - 1; i++)
		{
			scanf("%lld%lld", &u, &v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs1(1, 0);
		for (int i = 1; i <= n; i++)
			A[i] = max(0ll, -a[i]), B[i] = max(0ll, a[i]);
		for (int i = 1; i <= n; i++)
			dA[i] = A[i] - A[pa[i]], dB[i] = B[i] - B[pa[i]];
		dfs2(1, 0);
		printf("%lld\n", f[1][0] + f[1][1]);
	}
	return 0;
}

