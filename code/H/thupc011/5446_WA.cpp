#include<bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using namespace std;
#define int long long
inline int read(){
   int s=0,w=1;
   char ch=getchar();
   while(ch<'0'||ch>'9'){if(ch=='-')w=-1;ch=getchar();}
   while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
   return s*w;
}
int f[1<<20],g[1<<20],a[1<<20];
vector<int> e[1<<20];
int ans;
void dfs(int x,int fa=0)
{
	f[x]=g[x]=0;
	for(int y:e[x]) if(y!=fa)
	{
		dfs(y,x);
		ans-=min(f[x],f[y]);
		f[x]=max(f[x],f[y]);
		ans-=min(g[x],g[y]);
		g[x]=max(g[x],g[y]);	
	}
	int fx=0,gx=0,fy=1,gy=1;
	for(int y:e[x]) 
	{
		if(f[y]==f[x]&&fy) fy=0;
		else fx=max(fx,f[y]);
		if(g[y]==g[x]&&gy) gy=0;
		else gx=max(gx,g[y]);
	}
	// ans-=f[x]-fx;f[x]=fx;
	// ans-=g[x]-gx;g[x]=gx;
	fx=f[x]-fx,gx=g[x]-gx;
	
	if(a[x]+f[x]-g[x]<0)
	{
		int u=0-a[x]-f[x]+g[x];
		if(u<gx) g[x]-=u,u=0; else g[x]-=gx,u-=gx;
		ans+=u;
		f[x]+=u;
	}
	else if(a[x]+f[x]-g[x]>0)
	{
		int u=a[x]+f[x]-g[x];
		if(u<fx) f[x]-=u,u=0; else f[x]-=fx,u-=fx;
		ans+=a[x]+f[x]-g[x];
		g[x]+=a[x]+f[x]-g[x];
	}
}
signed main()
{
	for(int T=read();T--;)
	{
		int n=read();
		for(int i=1; i<=n; ++i ) a[i]=read(),e[i].clear();
		for(int i=1; i<n; ++i)
		{
			int u=read(),v=read();
			e[u].push_back(v),e[v].push_back(u);
		}	
		for(int rt=1; rt<=1; ++rt){
		ans=0;
		dfs(rt);
		printf("%lld ",ans);
		}
		puts("");
	}
	return 0;
}