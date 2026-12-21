#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+5,p=998244353;
int len,ans,n,k,rt,a[N],dep[N],stk[N],c[N],pre[N],suf[N],b[N],top;
vector<int>g[N];
bool cmp(int u,int v)
{
	if(a[u]!=a[v])return a[u]>a[v];
	return u>v;
}
void dfs1(int u,int fa)
{
	if(cmp(u,rt)&&a[u]-a[rt]==dep[u]+k)ans++;
	for(int v:g[u])if(v!=fa)
	{
		dep[v]=dep[u]+1;
		dfs1(v,u);
	}
}
void dfs2(int u,int fa,int pw)
{
	if(cmp(u,rt)&&a[u]-a[rt]==dep[u])
	{
		ans=(ans+pw)%p;
		pw=pw*2%p;
	}
	for(int v:g[u])if(v!=fa)
	{
		dep[v]=dep[u]+1;
		dfs2(v,u,pw);
	}
}
void dfs3(int u,int fa)
{
	c[u]=0;
	stk[++top]=u;
	if(cmp(u,rt)&&a[u]-a[rt]==dep[u]+k)
	{
		c[stk[top-len+1]]++;
	}
	for(int v:g[u])if(v!=fa)
	{
		dep[v]=dep[u]+1;
		dfs3(v,u);
	}
	top--;
}
void dfs4(int u,int fa)
{
	int cnt=0;
	for(int v:g[u])if(v!=fa)
	{
		stk[++cnt]=v;
		pre[cnt]=pre[cnt-1]*(c[v]+1)%p;
	}
	ans=(ans+b[u]*(pre[cnt]-1))%p;
	suf[cnt+1]=1;
	for(int i=cnt;i;i--)
	{
		suf[i]=suf[i+1]*(c[stk[i]]+1)%p;
		b[stk[i]]=b[u]*pre[i-1]%p*suf[i+1]%p;
	}
	for(int v:g[u])if(v!=fa)
	{
		dfs4(v,u);
	}
}
void solve()
{
	cin>>n>>k;
	for(int i=1;i<=n;i++)g[i].clear(),c[i]=0;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++)cin>>a[i];
	ans=n;
	if(k>0||((-k)&1))
	{
		for(int i=1;i<=n;i++)
		{
			rt=i;
			dep[i]=0;
			dfs1(i,0);
		}
		printf("%lld\n",ans%p);
		return;
	}
	if(k==0)
	{
		for(int i=1;i<=n;i++)
		{
			rt=i;
			dep[i]=0;
			dfs2(i,0,1);
		}
		printf("%lld\n",ans%p);
		return;
	}
	len=-k/2;
	for(int i=1;i<=n;i++)
	{
		rt=i;
		dep[i]=0;
		dfs3(i,0);
		b[i]=pre[0]=1;
		dfs4(i,0);
	}
	printf("%lld\n",ans%p);
}
signed main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;
	while(T--)solve();
}
