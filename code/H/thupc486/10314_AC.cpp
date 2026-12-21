#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pint;
const int N=2e6+114;
vector<int> G[N];
int n,a[N],f[N],g[N];
void dfs(int u,int fa){
	f[u]=g[u]=0;
	for(int v:G[u]){
		if(v!=fa){
			dfs(v,u);
			f[u]=max(f[u],f[v]);
			g[u]=max(g[u],g[v]);
		}
	}
	int t=a[u]+f[u]-g[u];
	if(t>0) g[u]+=t;
	else f[u]+=-t;
}
int ans=0;
void dfs2(int u,int fa,int ff,int fg){
	int l=G[u].size();
	vector<int> pref(l+1,0),preg(l+1,0),suff(l+1,0),sufg(l+1,0);
	for(int i=0;i<l;++i){
		int v=G[u][i];
		if(v!=fa){
			pref[i+1]=f[v];
			preg[i+1]=g[v];
			suff[i]=f[v];
			sufg[i]=g[v];
		}
	}
	for(int i=1;i<=l;++i){
		pref[i]=max(pref[i-1],pref[i]);
		preg[i]=max(preg[i-1],preg[i]);
	}
	for(int i=l-1;i>=0;--i){
		suff[i]=max(suff[i+1],suff[i]);
		sufg[i]=max(sufg[i+1],sufg[i]);
	}
	for(int i=0;i<l;++i){
		int v=G[u][i];
		if(v!=fa){
			int F=max({ff,pref[i],suff[i+1]});
			int G=max({fg,preg[i],sufg[i+1]});
			int t=a[u]+F-G;
			if(t>0) G+=t;
			else F+=-t;
			ans=min(ans,max(F,f[v])+max(G,g[v]));
			dfs2(v,u,F,G);
		}
	}
}
signed main(){
	std::ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T--){
		cin >> n;
		for(int i=1;i<=n;++i) cin >> a[i];
		for(int i=1;i<=n;++i) G[i].clear();
		for(int i=1,u,v;i<n;++i){
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		ans=0x3f3f3f3f3f3f3f3f;
		if(n==1){
			cout << abs(a[1]) << '\n';
			continue;
		}
		dfs(1,0);
		dfs2(1,0,0,0);
//		for(int i=1;i<=n;++i){
//			for(int j:G[i]){
//				dfs(i,j);
//				dfs(j,i);
//				ans=min(ans,max(f[i],f[j])+max(g[i],g[j]));
//			}
////			dfs(i,0);
////			ans=min(ans,f[i]+g[i]);
//		}
		cout << ans << '\n';
	}
	return 0;
}