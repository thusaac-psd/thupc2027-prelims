#include<bits/stdc++.h>
using ll=long long;
using namespace std;
constexpr int N=2005;
constexpr int mod=1e9+7;
int n, k;
int a[N], d[N], dep[N], rt;
vector<int> e[N];
map<int, int> mp[N];
int f[N];
ll res;
vector<int> stk;
void dfs(int x, int fa)
{
	stk.push_back(x);
	for(int v : e[x])
	{
		if(v==fa) continue;
		if(k<0 && (k%2==0) && stk.size()>=-k/2)
		{
			if(k==-2) mp[v][a[v]]++;
			else mp[stk[stk.size()-(-k/2)+1]][a[v]]++;
		}
		dep[v]=dep[x]+1;
		dfs(v, x);
	}
	stk.pop_back();
}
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
	if(x==rt) res=(res+f[x]+1)%mod;
	if(dep[x]==a[x]-a[rt]) f[x]=(f[x]*2+1)%mod;
}
ll qpow(ll a, ll b)
{
	ll res=1;
	for(; b; b>>=1, a=a*a%mod) if(b&1) res=res*a%mod;
	return res;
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
		for(int j=1; j<=n; j++) mp[j].clear();
		dep[i]=0;
		dfs(i, 0);
		if(k<0 && (k%2==0))
		{
			for(int j=1; j<=n; j++)
			{
				//dep[j]+(-k/2)==abs(a[i]-a[x])
				if(dep[j]+(k/2)<=0) continue;
				ll X=a[i]+dep[j]+(k/2);
				ll sum=1, now=mod-1;
				for(int v : e[j])
				{
					if(dep[v]<dep[j]) continue;
					sum=sum*(mp[v][X]+1)%mod;
					now=(now+mod-mp[v][X])%mod;
				}
				res=(res+sum+now)%mod;
				X=a[i]-(dep[j]+(k/2));
				sum=1, now=mod-1;
				for(int v : e[j])
				{
					if(dep[v]<dep[j]) continue;
					sum=sum*(mp[v][X]+1)%mod;
					now=(now+mod-mp[v][X])%mod;
				}
				res=(res+sum+now)%mod;
			}
			for(int j=1; j<=m; j++)
			{
				ll sum=1, now=mod-1;
				for(int v : e[i])
				{
					sum=sum*(mp[v][d[j]]+1)%mod;
					now=(now+mod-mp[v][d[j]])%mod;
				}
				res=(res+sum+now)%mod;
			}
			for(int j=i+1; j<=n; j++) if(a[i]==a[j] && dep[j]+k==0) res=(res+mod-1)%mod;
		}
		for(int j=i+1; j<=n; j++) if(abs(a[i]-a[j])==dep[j]+k) res=(res+1)%mod;
	}
	cout<<res<<'\n';
}
int main()
{
	int T;
	cin>>T;
	while(T--) work();
}