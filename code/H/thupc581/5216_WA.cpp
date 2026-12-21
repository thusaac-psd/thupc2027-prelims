#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t,n,ans,w[2000005],a[2000005],b[2000005];
vector<ll> e[2000005];
void dfs(ll x,ll fa)
{
	ll mx[2],cmx[2];
	mx[0]=0;mx[1]=0;cmx[0]=0;cmx[1]=0;
	a[x]=0;b[x]=0;
	for(ll nd:e[x])
	{
		if(nd==fa) continue;
		dfs(nd,x);
		if(a[nd]>mx[0]) cmx[0]=mx[0],mx[0]=a[nd];
		else if(a[nd]>cmx[0]) cmx[0]=a[nd];
		if(b[nd]>mx[1]) cmx[1]=mx[1],mx[1]=b[nd];
		else if(b[nd]>cmx[1]) cmx[1]=b[nd];
		a[x]=max(a[x],a[nd]);
		b[x]=max(b[x],b[nd]);
	}
	if(w[x]+a[x]-b[x]>=0)
	{
		ll tt=w[x]+a[x]-b[x];
		ll d=mx[0]-cmx[0];
		if(tt<=d) ans+=tt,a[x]-=tt;
		else ans+=d,b[x]+=tt-d,a[x]-=d;
	}
	else
	{
		ll tt=-(w[x]+a[x]-b[x]);
		ll d=mx[1]-cmx[1];
		if(tt<=d) ans+=tt,b[x]-=tt;
		else ans+=d,a[x]+=tt-d,b[x]-=d;
	}
}
void szzakioi()
{
	ans=0;
	scanf("%lld",&n);
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<=n;i++) scanf("%lld",&w[i]);
	for(int i=1;i<n;i++)
	{
		ll uu=0,vv=0;
		scanf("%lld%lld",&uu,&vv);
		e[uu].push_back(vv);
		e[vv].push_back(uu); 
	}
	dfs(1,0);
	printf("%lld\n",ans+a[1]+b[1]);
}
int main()
{
	scanf("%lld",&t);
	while(t--) szzakioi();
	return 0;
}