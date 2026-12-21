#include<bits/stdc++.h>
#define ll long long
#define N 2000010
using namespace std;
ll T,n,u,v,ans,a[N],p[N],d[N];
vector<ll>e[N];
void dfs(ll u,ll f){
	ll mp=0,sp=0,md=0,sd=0,x;
	for(ll v:e[u])if(v^f){
		dfs(v,u);
		if(p[v]>mp)sp=mp,mp=p[v];
		else sp=max(sp,p[v]);
		if(d[v]>md)sd=md,md=d[v];
		else sd=max(sd,d[v]);
	}x=a[u]+sp-sd,p[u]=sp,d[u]=sd;
	if(x>0)d[u]+=x;else p[u]-=x;
	ans+=max(0ll,mp-p[u])+max(0ll,md-d[u]);
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(cin>>T;T--;){
		cin>>n,ans=0;
		for(ll i=1;i<=n;i++)cin>>a[i],e[i].clear();
		for(ll i=1;i<n;i++)cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		dfs(1,0),cout<<ans+p[1]+d[1]<<"\n";
	}
	return 0;
}