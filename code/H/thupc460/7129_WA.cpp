#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,n,a[2000005],ans,b[2000005],c[2000005];
vector<int>g[2000005];
void dfs(int u,int fa){
	for(int v:g[u]){
		if(v==fa)continue;
		dfs(v,u);
		b[u]=max(b[u],b[v]);
		c[u]=max(c[u],c[v]);
	}
	int d=a[u]-a[fa];
	if(d>=0){
		int tmp=min(d,b[u]);
		d-=tmp;
		ans+=tmp;
		int xb=b[u]-tmp,xc=c[u];
		{
			int z=min(xb,xc);
			ans+=2*z;
			xb-=z,xc-=z;
		}
		b[u]=0;
		c[u]=d;
		for(int v:g[u]){
			if(v==fa)continue;
			b[u]+=max(b[v]-tmp,0ll);
			c[u]+=c[v];
		}
		if(xc*2<=c[u]){
			b[u]+=xc;
			c[u]=d;
			ans+=xc;
		}
	}else{
		d=-d;
		int tmp=min(d,c[u]);
		d-=tmp;
		ans+=tmp;
		int xb=c[u]-tmp,xc=b[u];
		{
			int z=min(xb,xc);
			ans+=2*z;
			xb-=z,xc-=z;
		}
		c[u]=0;
		b[u]=d;
		for(int v:g[u]){
			if(v==fa)continue;
			c[u]+=max(c[v]-tmp,0ll);
			b[u]+=c[v];
		}
		if(xc*2<=b[u]){
			c[u]+=xc;
			b[u]=d;
			ans+=xc;
		}
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			b[i]=c[i]=0;
			g[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		cout<<ans+b[1]+c[1]<<'\n';
	}
	return 0;
}
/*
ab->aaba->aabaaa->abaa->ba
*/