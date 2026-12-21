#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=2000006;
ll T,n,a[N],ans,b[N],c[N];
vector<ll> to[N];
void dfs(ll u,ll fa){
	b[u]=c[u]=0;
	ll mxb=0,mx2b=0,mxc=0,mx2c=0;
	for(ll v:to[u]){
		if(v==fa)continue;
		dfs(v,u);
		if(b[v]>=mxb){
			mx2b=mxb;
			mxb=b[v];
		}
		else if(b[v]>mx2b){
			mx2b=b[v];
		}
		if(c[v]>=mxc){
			mx2c=mxc;
			mxc=c[v];
		}
		else if(c[v]>mx2c){
			mx2c=c[v];
		}
	}
	for(ll v:to[u]){
		if(v==fa)continue;
		ans-=min(b[v],mx2b);
		ans-=min(c[v],mx2c);
	}
	ans+=mx2b;
	ans+=mx2c;
	a[u]+=mx2b-mx2c;
	b[u]+=mx2b;
	c[u]+=mx2c;
	ll freeb=mxb-mx2b,freec=mxc-mx2c;
	if(a[u]>0){
		ll x=min(freec,a[u]);
		a[u]-=x;
		freec-=x;
		c[u]+=x;
	}
	else if(a[u]<0){
		ll x=min(freeb,-a[u]);
		a[u]+=x;
		freeb-=x;
		b[u]+=x;
	}
	if(freeb>0&&freec>0){
		b[u]+=min(freeb,freec);
		c[u]+=min(freeb,freec);
	}
	if(a[u]>0){
		ans+=a[u];
		c[u]+=a[u];
		a[u]=0;
	}
	else if(a[u]<0){
		ans+=-a[u];
		b[u]+=-a[u];
		a[u]=0;
	}
}
void solve(){
	ans=0;
	dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(ll i=1;i<=n;++i)cin>>a[i];
		ll u,v;
		for(ll i=1;i<n;++i){
			cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		solve();
		for(ll i=1;i<=n;++i){
			to[i].clear();
		}
	}
	return 0;
}
