#include<bits/stdc++.h>
using namespace std;
const int N = 2e6 + 5;
long long a[N];
int head[N],nxt[2 * N],to[2 * N],cur = 0;
void add(int u,int v)
{
	nxt[++ cur] = head[u];
	head[u] = cur;
	to[cur] = v;
}
long long ad[N],mi[N],dp[N];
void dfs(int u,int last)
{
	dp[u] = 0;
	long long mxa1 = 0,mxa2 = 0,mxm1 = 0,mxm2 = 0;
	long long suma = 0,summ = 0;
	for(int i = head[u];i;i = nxt[i])
	{
		int v = to[i];
		if(v == last) continue;
		dfs(v,u);
		if(mxa1 <= ad[v])
		{
			mxa2 = mxa1;
			mxa1 = ad[v];
		}
		else if(mxa2 <= ad[v])
		{
			mxa2 = ad[v];
		}
		if(mxm1 <= mi[v])
		{
			mxm2 = mxm1;
			mxm1 = mi[v];
		}
		else if(mxm2 <= mi[v])
		{
			mxm2 = mi[v];
		}
		suma += ad[v];
		summ += mi[v];
		dp[u] += dp[v];
	}
//	cout << mxa1 << ' ' << mxm1 << ' ' << dp[u] << ' ';
	dp[u] += mxa1 + mxm1 - suma - summ;
//	cout << dp[u] << '\n';
	ad[u] = mxa2;
	mi[u] = mxm2;
	a[u] += ad[u] - mi[u];
//	cout << a[u] << '\n';
	if(a[u] > 0)
	{
		mi[u] += a[u];
		dp[u] += max(0ll,a[u] - (mxm1 - mxm2));
	}
	else
	{
		ad[u] -= a[u];
		dp[u] += max(0ll,0ll - a[u] - (mxa1 - mxa2));
	}
//	cout << u << ' ' << dp[u] << ' ' << a[u] << ' ' << ad[u] << ' ' << mi[u] << '\n';
}
void solve()
{
	cur = 0;
	int n;
	cin >> n;
	for(int i = 1;i <= n;i ++)
	{
		head[i] = 0;
		cin >> a[i];
		ad[i] = 0;
		mi[i] = 0;
	}
	for(int i = 1;i < n;i ++)
	{
		int u,v;
		cin >> u >> v;
		add(u,v);
		add(v,u);
	}
	dfs(1,0);
	cout << dp[1] << '\n';
}
int main()
{
	ios :: sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T --)
	{
		solve();
	}
	return 0;
}