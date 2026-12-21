#include <bits/stdc++.h>

#define N 2000005

typedef long long ll;

using namespace std;

int a[N];
ll ans,f[N],f2[N];

vector<int>g[N];

ll calc(vector<array<ll,3>>& q,ll x,ll y)
{
	ll ans=0;
	for(auto [a,b,z]:q)
	{
		ans+=min(x,a)+min(y,b);
		ans+=max(0ll,min(min(x-a,y-b),z));
	}
	return ans;
}
pair<ll,ll> sol(vector<array<ll,3>>& q,int a)
{
	auto w=[&](ll i)
	{return calc(q,i+max(0,-a),i+max(0,a));};
	ll l=1,r=1e16,f=0,f2=0;
	while(l<=r)
	{
		ll md=(l+r)>>1,vl=w(md)-w(md-1);
		if(vl>=2)l=(f=md)+1;
		else r=md-1;
	}
	l=1;r=1e16;
	while(l<=r)
	{
		ll md=(l+r)>>1,vl=w(md)-w(md-1);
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
	vector<array<ll,3>>q;
	for(auto v:g[u])
		if(v!=fa)
		{
			q.push_back({f[v]+max(0,-a[v]),
						f[v]+max(0,a[v]),
						f2[v]});
		}
	auto [x,y]=sol(q,a[u]);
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
