#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3f

const int N=2e6+5;
int n,a[N],T;
int to[N<<1],nxt[N<<1],h[N],tot;
int dp1[N],dp2[N];
int ans=-inf;

void add(int u,int v)
{
	to[++tot]=v;
	nxt[tot]=h[u];
	h[u]=tot;
}

void clear()
{
	ans=-inf;tot=0;
	for(int i=1;i<=n;++i) dp1[i]=dp2[i]=-inf,h[i]=0;
	for(int i=1;i<=n*2;++i) to[i]=0,nxt[i]=0;
}

void dfs(int u,int fa)
{
	int maxn11=-inf,maxn21=-inf,maxn12=-inf,maxn22=-inf,sum=-inf;
	for(int i=h[u];i;i=nxt[i])
	{
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		int x=dp1[v],y=dp2[v];
		if(maxn11!=-inf) sum=max(sum,x+maxn11);
		if(maxn21!=-inf) sum=max(sum,y+maxn21);
		if(x>=maxn11) maxn12=maxn11,maxn11=max(maxn11,x);
		else maxn12=max(maxn12,x);
		if(y>=maxn21) maxn22=maxn21,maxn21=max(maxn21,y);
		else maxn22=max(maxn22,y);
	}
	dp1[u]=max(maxn11,a[u]+max(0ll,maxn21));
	dp2[u]=max(maxn21,-a[u]+max(0ll,maxn11));
	ans=max(max(dp1[u],dp2[u]),max(sum,ans));
	ans=max(ans,-a[u]+maxn11+maxn12);
	ans=max(ans,a[u]+maxn21+maxn22);
}

void solve()
{
	cin >>n;
	for(int i=1;i<=n;++i) cin >>a[i];
	for(int i=1,u,v;i<n;++i)
	{
		cin >>u>>v;
		add(u,v);add(v,u);
	}
	dfs(1,1);
	cout <<ans<<'\n';
	clear();
}

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >>T;
    while(T--) {solve();}
    return 0;
}
