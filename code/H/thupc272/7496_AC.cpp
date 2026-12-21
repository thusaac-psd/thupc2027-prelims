#include <bits/stdc++.h>
using namespace std;

namespace tymxz{
	const int N=2e6+7;
	typedef long long ll;
	int n,a[N],b[N];
	vector<int> g[N];
	ll dp1[N],dp2[N],ans;
	int chk(int u,int v){
		if((a[u]<0)^(a[v]<0)) return 0;
		return min(b[u],b[v]);
	}
	void dfs1(int u,int fa){
		dp1[u]=b[u];
		for(int v:g[u]){
			if(v==fa) continue;
			dfs1(v,u);
			dp1[u]=max(dp1[u],dp1[v]+b[u]-chk(u,v));
		}
	}
	void dfs2(int u,int fa){
		ll mx=dp2[u]+b[u]-chk(u,fa),se=0;
		int p=0;
		for(int v:g[u]){
			if(v==fa) continue;
			ll w=dp1[v]+b[u]-chk(u,v);
			if(mx<w) se=mx,mx=w,p=v;
			else if(se<w) se=w;
		}
		for(int v:g[u]){
			if(v==fa) continue;
			dp2[v]=(v==p?se:mx);
			dfs2(v,u);
		}
		ans=max(ans,mx);
	}
	void subt(){
		cin>>n;
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<=n;i++) cin>>a[i],b[i]=abs(a[i]);
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans=0;
		dfs1(1,0);
		dfs2(1,0);
		cout<<ans<<'\n';
	}
}
int T;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--) tymxz::subt();
	return 0;
}
