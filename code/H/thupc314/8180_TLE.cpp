#include <bits/stdc++.h>

#define N 2000005

typedef long long ll;

using namespace std;

int tl,a[N];
ll ans,f[N],f2[N];

ll q[N][3];
vector<int>g[N];

ll calc(ll x,ll y)
{
	ll ans=0;
	for(int i=1;i<=tl;++i)
	{
		ans+=min(x,q[i][0])+min(y,q[i][1]);
		ans+=max(0ll,min(min(x-q[i][0],y-q[i][1]),q[i][2]));
	}
	return ans;
}
ll delta(ll x,ll y)
{
	ll ans=0;
	for(int i=1;i<=tl;++i)
	{
		ans+=min(x,q[i][0])+min(y,q[i][1]);
		ans+=max(0ll,min(min(x-q[i][0],y-q[i][1]),q[i][2]));
		ans-=min(x-1,q[i][0])+min(y-1,q[i][1]);
		ans-=max(0ll,min(min(x-1-q[i][0],y-1-q[i][1]),q[i][2]));
		if(ans>=2)break;
	}
	return ans;
}
pair<ll,ll> sol(int a)
{
	auto w=[&](ll i)
	{return calc(i+max(0,-a),i+max(0,a));};
	ll l=1,r=1e16,f=0,f2=0;
	while(l<=r)
	{
		ll md=(l+r)>>1,vl=delta(md+max(0,-a),md+max(0,a));
		if(vl>=2)l=(f=md)+1;
		else r=md-1;
	}
	l=1;r=1e16;
	while(l<=r)
	{
		ll md=(l+r)>>1,vl=delta(md+max(0,-a),md+max(0,a));
		if(vl>0)l=(f2=md)+1;
		else r=md-1;
	}
	ans+=f*2+abs(a)-w(f);
	return {f,f2-f};
}
void dfs(int u,int fa)
{
	for(auto v:g[u])
		if(v!=fa)
			dfs(v,u);
	tl=0;
	for(auto v:g[u])
		if(v!=fa)
		{
			q[++tl][0]=f[v]+max(0,-a[v]);
			q[tl][1]=f[v]+max(0,a[v]);
			q[tl][2]=f2[v];
		}
	auto [x,y]=sol(a[u]);
	f[u]=x;f2[u]=y;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--)
	{
		int i,n,u,v;
		cin>>n;
		for(i=1;i<=n;++i)
		{
			cin>>a[i];
			g[i].clear();
		}
		for(i=1;i<n;++i)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		int rt=1;
		ans=0;dfs(rt,0);
		cout<<ans<<'\n';
	}
	return 0;
}
