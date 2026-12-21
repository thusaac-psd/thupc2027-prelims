#include<bits/stdc++.h>
#define N 2000200
#define int long long
#define oo (1ll<<60)
int read()
{
    int x=0,f=0; char ch=getchar();
    while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return f?-x:x;
}

int n,a[N];
std::vector<std::pair<int,int>>G[N];

void add(int u,int v,int k)
{
	G[u].push_back({v,k});
	G[v].push_back({u,k});
}

void cmax(int &x,int y){x<y?x=y:0;}

int f[N],ans;

void dfs(int u,int fa=0)
{
	int fir=abs(a[u]),sec=fir;
	for(auto [v,k]:G[u]) if(v!=fa)
	{
		dfs(v,u);
		int w=k+f[v];
		if(w>=fir) sec=fir,fir=w;
		else cmax(sec,w);
	}
	cmax(ans,fir+sec);
	f[u]=fir;
}

void work()
{
	n=read();
	for(int i=1;i<=n;++i) a[i]=read(),G[i].clear();
	for(int u,v,i=n;--i;)
	{
		u=read(),v=read();
		add(u,v,abs(a[u]-a[v]));
	}
	ans=-oo;
	dfs(1);
	printf("%lld\n",ans/2);
}

main()
{
	for(int t=read();t--;work());
}