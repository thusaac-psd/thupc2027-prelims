#include<bits/stdc++.h>
using ll=long long;
using namespace std;
constexpr int N=2005;
constexpr int mod=998244353;
int n, k;
int a[N], d[N], dep[N], rt;
vector<int> e[N];
map<int, int> mp[N];
void dfs(int x, int fa)
{
	if(dep[x]*2==-k) mp[rt][a[x]]++;
	for(int v : e[x])
	{
		if(v==fa) continue;
		dep[v]=dep[x]+1;
		dfs(v, x);
	}
}
int f[N];
ll res;
void dfs1(int x, int fa)
{
	f[x]=0;
	for(int v : e[x])
	{
		if(v==fa) continue;
		dep[v]=dep[x]+1;
		dfs1(v, x);
		f[x]=(f[x]+f[v])%mod;
	}
	if(x==rt)
	{
		res=(res+f[x]+1)%mod;
	}
	if(dep[x]==a[x]-a[rt]) f[x]=(f[x]*2+1)%mod;
}
void work()
{
	cin>>n>>k;
	for(int i=1; i<=n; i++) e[i].clear();
	for(int i=1, u, v; i<n; i++)
	{
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1; i<=n; i++) cin>>a[i], d[i]=a[i];
	sort(d+1, d+n+1);
	int m=unique(d+1, d+n+1)-d-1;
	res=0;
	if(k==0)
	{
		for(int i=1; i<=n; i++)
		{
			rt=i;
			dep[i]=0;
			dfs1(i, 0);
		}
		cout<<res<<'\n';
		return;
	}
	res=n;
	for(int i=1; i<=n; i++)
	{
		for(auto v : e[i])
		{
			dep[v]=1;
			rt=v;
			mp[rt].clear();
			dfs(v, i);
		}
		for(int j=1; j<=m; j++)
		{
			ll sum=1, now=0;
			for(auto v : e[i]) sum=sum*(mp[v][d[j]]+1)%mod, now=(now+mod-mp[v][d[j]])%mod;
			now=(now+sum-1)%mod;
			res=(res+now)%mod;
		}
		for(int j=i+1; j<=n; j++) if(a[i]!=a[j] && abs(a[i]-a[j])==dep[j]+k) res=(res+1)%mod;
	}
	cout<<res<<'\n';
}
int main()
{
	int T;
	cin>>T;
	while(T--) work();
}