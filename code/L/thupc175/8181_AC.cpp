#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,md=1e9+7;
void inline add(int &x,int y)
{
	x+=y-(x+y>=md?md:0);
}
void inline del(int &x,int y)
{
	x-=y-(x<y?md:0);
}
int inline inc(int x,int y)
{
	return x+y-(x+y>=md?md:0);
}
int inline sub(int x,int y)
{
	return x-y+(x<y?md:0);
}
struct edge{
	int to,next;
}g[N*2];

int head[N],num,X,pw[N],a[N],dep[N],k,n,b[N],vis[N];
void addd(int u,int v)
{
	num++;
	g[num].to=v;
	g[num].next=head[u];
	head[u]=num;
}
int ans,z;
void dfs3(int u,int fa)
{
	if((a[u]>a[X]||(a[u]==a[X]&&u>X))&&a[u]-a[X]==dep[u]+k) add(ans,1);
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs3(v,u);
	}
}
void dfs2(int u,int fa,int cnt)
{
	bool flag=(a[u]>a[X]||(a[u]==a[X]&&u>X))&&(a[u]-a[X]==dep[u]+k);
	if(flag) add(ans,pw[cnt]);
//	cout<<":"<<u<<' '<<fa<<' '<<cnt<<endl;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs2(v,u,cnt+flag);
	}
}
void dfs(int u,int fa)
{
	b[dep[u]]=u;
	if((a[u]>a[X]||(a[u]==a[X]&&u>X))&&a[u]-a[X]==dep[u]+k) 
	{
		if(dep[u]<z) add(ans,1);
		if(dep[u]>=z-1) vis[b[dep[u]-z+1]]++;
	}
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs(v,u);
	}
}
int inv[N];
void dfs1(int u,int fa,int res)
{
	int cnt=0,val=1;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		val=1ll*val*vis[v]%md;
	}
	add(ans,1ll*res*(val-1)%md);
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dfs1(v,u,1ll*res*val%md*inv[vis[v]]%md);
	}
}
void work(int u)
{
	X=u,dep[u]=0;
	if(k<0)
	{
		if((-k)&1)
		{
			dfs3(u,0);	
		}
		else
		{
			z=(-k/2);
			for(int i=1;i<=n;i++) vis[i]=1;
			dfs(u,0);
		//	for(int i=1;i<=n;i++) cout<<vis[i]<<' ';
		//	cout<<endl;
			dfs1(u,0,1);
		}
	}
	else if(k==0)
	{
		dfs2(u,0,0);
	}
	else
	{
		dfs3(u,0);
	}
}


int main()
{
	pw[0]=1;
	for(int i=1;i<=2000;i++) pw[i]=1ll*pw[i-1]*2%md;
	inv[1]=1;
	for(int i=2;i<=2000;i++) inv[i]=1ll*inv[md%i]*(md-md/i)%md;
	int T;
	cin>>T;
	while(T--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++) head[i]=0;
		num=0;
		int u,v;
		for(int i=1;i<n;i++)
		{
			cin>>u>>v;
			addd(u,v),addd(v,u);
		}	
		for(int i=1;i<=n;i++) cin>>a[i];
		ans=n;
		for(int u=1;u<=n;u++)
			work(u);//,cout<<ans<<endl;
		cout<<ans<<'\n';
	}
}