#include <iostream>
#include <cstdio>
#include <vector>
#include <cmath>
#define int long long
using namespace std;
typedef long long LL;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(LL x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
const int N=2e6+5;
const LL inf=1e18;
int n,tot,a[N],mx[N],dfl[N],dfr[N],rk[N],A[N];
LL pre[N],suf[N];
LL ans;
vector<int> e[N];
void dfs(int u,int fa)
{
	dfl[u]=dfr[u]=++tot,rk[tot]=u;
	mx[u]=a[u];
	for(auto it=e[u].begin();it!=e[u].end();it++)
	{
		int v=*it;
		if(v==fa) continue;
		dfs(v,u);
		mx[u]=max(mx[u],mx[v]);
		dfr[u]=dfr[v];
	}
}
//int m,c[N];
void solve()
{
	LL res=0;
	while(1)
	{
		bool fl=false;
		for(int i=1;i<=n;i++)
			if(a[i]) fl=true;
		if(!fl) break;
		tot=0;
		dfs(1,0);
		pre[0]=suf[n+1]=-inf;
		for(int i=1;i<=n;i++) pre[i]=max(pre[i-1],(LL)a[rk[i]]);
		for(int i=n;i>=1;i--) suf[i]=max(suf[i+1],(LL)a[rk[i]]);
		LL V=0;
		for(int i=1;i<=n;i++) V=max(V,(LL)a[i]);
		res+=V;
		for(int i=1;i<=n;i++)
		{
			LL v1=-inf,v2=-inf;
			for(auto it=e[i].begin();it!=e[i].end();it++)
			{
				int v=*it;
				LL val;
				if(dfl[v]<dfl[i]) val=max(pre[dfl[i]-1],suf[dfr[i]+1]);
				else val=mx[v];
				if(val>=v1) v2=v1,v1=val;
				else v2=max(v2,val);
			}
			if(a[i]>0||v2>0) a[i]-=max(a[i],v2);
		}
		for(int i=1;i<=n;i++) a[i]=-a[i];
	}
	ans=min(ans,res);
}
signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=read();
	while(T--)
	{
		n=read();
		for(int i=1;i<=n;i++) A[i]=read(),e[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			u=read(),v=read();
			e[u].push_back(v);
			e[v].push_back(u);
		}
		
		ans=inf;
		
		for(int i=1;i<=n;i++) a[i]=A[i];
		solve();
		for(int i=1;i<=n;i++) a[i]=-A[i];
		solve();
		print(ans),putchar('\n');
	}
	
	return 0;
}
/*
1
5
2 -1 2 3 1
1 2
2 3
3 4
4 5

1
4
3 -1 -1 3
1 2
2 3
3 4
*/