#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
const int N=4000,mod=1000000007;
int inv[N],k,tot,head[N],nxt[N],to[N],a[N],p[N],q[N],ans,d[N],dp[N],c[N],s[N];
void add(int u,int v)
{
	nxt[tot]=head[u];
	to[tot]=v;
	head[u]=tot++;
}
bool cmp(int x,int y)
{
	return a[x]<a[y];
}
void dfs0(int u,int f,int x)
{
	int i,v;
	if (q[u]>q[x]&&a[u]==a[x]+d[u])
	{
		ans=(ans+dp[u])%mod;
		for (i=head[u];i>=0;i=nxt[i])
		{
			v=to[i];
			if (v==f) continue;
			d[v]=d[u]+1;
			dp[v]=dp[u]*2%mod;
			dfs0(v,u,x);
		}
	}
	else for (i=head[u];i>=0;i=nxt[i])
	{
		v=to[i];
		if (v==f) continue;
		d[v]=d[u]+1;
		dp[v]=dp[u];
		dfs0(v,u,x);
	}
}
void dfs1(int u,int f,int x)
{
	int i,v;
	if (q[u]>q[x]&&a[u]==a[x]+d[u]-k) ans++;
	for (i=head[u];i>=0;i=nxt[i])
	{
		v=to[i];
		if (v==f) continue;
		d[v]=d[u]+1;
		dfs1(v,u,x);
	}
}
void dfs2(int u,int f,int x)
{
	int i,v;
	s[d[u]]=u;
	if (q[u]>q[x]&&a[u]==a[x]+d[u]-k) c[s[d[u]-k/2+1]]++;
	for (i=head[u];i>=0;i=nxt[i])
	{
		v=to[i];
		if (v==f) continue;
		d[v]=d[u]+1;
		dfs2(v,u,x);
	}
}
void dfs3(int u,int f,int x)
{
	int y,i,v;
	y=1;
	for (i=head[u];i>=0;i=nxt[i])
	{
		v=to[i];
		if (v!=f) y=(long long)y*c[v]%mod;
	}
	ans=(ans+dp[u]*(y-1ll))%mod;
	for (i=head[u];i>=0;i=nxt[i])
	{
		v=to[i];
		if (v==f) continue;
		dp[v]=(long long)dp[u]*y%mod*inv[c[v]]%mod;
		dfs3(v,u,x);
	}
}
int main()
{
	int i,T,n,u,v,j;
	inv[1]=1;
	for (i=2;i<N;i++) inv[i]=(long long)inv[mod%i]*(mod-mod/i)%mod;
	for (scanf("%d",&T);T;T--)
	{
		scanf("%d%d",&n,&k);
		k*=-1;
		tot=0;
		for (i=1;i<=n;i++) head[i]=-1;
		for (i=0;i<n-1;i++)
		{
			scanf("%d%d",&u,&v);
			add(u,v);
			add(v,u);
		}
		for (i=1;i<=n;i++) scanf("%d",&a[i]);
		for (i=1;i<=n;i++) p[i]=i;
		sort(p+1,p+n+1,cmp);
		for (i=1;i<=n;i++) q[p[i]]=i;
		ans=n;
		if (!k)
		{
			for (i=1;i<=n;i++)
			{
				d[i]=0;
				dp[i]=1;
				dfs0(i,0,i);
			}
			printf("%d\n",ans);
			continue;
		}
		if (k<0||k&1)
		{
			for (i=1;i<=n;i++)
			{
				d[i]=0;
				dfs1(i,0,i);
			}
			printf("%d\n",ans);
			continue;
		}
		for (i=1;i<=n;i++)
		{
			d[i]=0;
			dp[i]=1;
			for (j=1;j<=n;j++) c[j]=1;
			dfs2(i,0,i);
			dfs3(i,0,i);
		}
		printf("%d\n",ans);
	}
	return 0;
}