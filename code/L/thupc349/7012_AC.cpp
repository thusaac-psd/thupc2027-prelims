#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+5,p=1e9+7;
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
	ans=(ans+b[u]*(pre[cnt]+p-1))%p;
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
void dfs(int u,int fa)
{
	for(int v:g[u])if(v!=fa)
	{
		dep[v]=dep[u]+1;
		dfs(v,u);
	}
}
void solve()
{
	cin>>n>>k;
	//n=15,k=-6+(rand()%12);
	for(int i=1;i<=n;i++)g[i].clear(),c[i]=0;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		//u=i+1,v=rand()%i+1;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		//a[i]=rand()%n;
	}
	ans=n;
	if(k>0||((-k)&1))
	{
		for(int i=1;i<=n;i++)
		{
			rt=i;
			dep[i]=0;
			dfs1(i,0);
		}
	}
	else if(k==0)
	{
		for(int i=1;i<=n;i++)
		{
			rt=i;
			dep[i]=0;
			dfs2(i,0,1);
		}
	}
	else
	{
		len=-k/2;
		for(int i=1;i<=n;i++)
		{
			rt=i;
			dep[i]=0;
			dfs3(i,0);
			b[i]=pre[0]=1;
			dfs4(i,0);
		}
	}/*
	int ans1=0;
	int dis[25][25];
	for(int i=1;i<=n;i++)
	{
		dep[i]=0;
		dfs(i,0);
		for(int j=1;j<=n;j++)dis[i][j]=dep[j];
	}
	for(int i=1;i<1<<n;i++)
	{
		bool ok=1;
		for(int j=1;j<=n;j++)if(i&(1<<j-1))
		{
			for(int kk=j+1;kk<=n;kk++)if(i&(1<<kk-1))
			{
				ok&=abs(a[j]-a[kk])==dis[j][kk]+k;
			}
		}
		ans1+=ok;
	}
	if(ans!=ans1)
	{
		int x=1;
	}
	assert(ans==ans1);*/
	printf("%lld\n",ans%p);
}
signed main()
{
	srand(time(0));
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;
	while(T--)solve();
}
