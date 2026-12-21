#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll n;
ll a[2100000],b[2100000];
ll nm[2100000];
ll ans;

void init(){
	ans=0;
	for (int i=1;i<=n;i++){
		a[i]=0;b[i]=0;nm[i]=0;
	}
}

void dfs(ll u){
	while (nm[u]>=n&&nm[u]<=2*n){
		ll v=nm[u]-n;
		ll le=b[u]+abs(a[u]-a[v]);
		ans=max(ans,le+b[v]);
		b[v]=max(b[u],le);
		nm[v]-=n+u;
		nm[u]=0;
		u=v;
	}
}

void solve(){
	cin>>n;
	init();
	for (int i=1;i<=n;i++){
		cin>>a[i];
		b[i]=a[i];
		if (b[i]<0) b[i]=-b[i];
		ans=max(ans,b[i]*2);
	}
	for (int i=1;i<n;i++){
		ll u,v;
		cin>>u>>v;
		nm[u]+=n+v;
		nm[v]+=n+u;
	}
	for (int i=1;i<=n;i++){
		dfs(i);
	}
	cout<<ans/2<<'\n';
}

ll T;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while (T--) solve();
	return 0;
}