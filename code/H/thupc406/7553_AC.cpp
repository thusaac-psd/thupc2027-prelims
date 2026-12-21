#include<bits/stdc++.h>
#define ll long long
using namespace std;
int t;
int n;
vector<int>e[2000006],now;
ll a[2000006];
ll pre[2000005],suf[2000005];
int fa[2000005];
void update(int u,ll x)
{
	if(x>pre[u])
	{
		ll tt=pre[u];
		pre[u]=x;
		x=tt;
	}
//	pre[u]=max(pre[u],x);
	suf[u]=max(suf[u],x);
}
signed main()
{
	scanf("%d",&t);
	while(t--)
	{
		now.clear();
		scanf("%d",&n);
		for(int i=1;i<=n;i++)
			e[i].clear();
		for(int i=1;i<=n;i++)
			scanf("%lld",&a[i]);
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=1;i<=n;i++)
			pre[i]=max(0ll,a[i]),suf[i]=max(0ll,a[i]);
		now.push_back(1);
		for(int i=0;i<n;i++)
		{
			int u=now[i];
			for(auto v:e[u])
			{
				if(v==fa[u])
					continue;
				fa[v]=u;
				now.push_back(v);
			}
		}
		a[0]=pre[0]=suf[0]=0;
		for(int i=n-1;i>=0;i--)
		{
			int v=now[i],u=fa[v];
			ll dis=a[v]-a[u];
			update(u,pre[v]-min(0ll,dis));
			update(u,suf[v]-max(0ll,dis));
		}
		cout<<pre[0]+suf[0]<<"\n";
	}
	return 0;
}