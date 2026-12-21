#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+6;
ll T,n,ans,a[N],vis[N],f[N],g[N];
pair<int,int> E[N];
vector<int> e[N];
void dfs(int u,int fa) {
	g[u]=a[u]; vis[u]=1;
	for(int v:e[u]) if(v!=fa) {
		dfs(v,u);
		g[u]+=max(0LL,g[v]-a[u]);
		f[u]+=f[v];
	}
	f[u]+=g[u];
}
void solve() {
	cin>>n; ans=0;
	for(int i=1;i<=n;i++) vis[i]=f[i]=g[i]=0;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,u,v;i<n;i++) {
		cin>>u>>v; E[i]={u,v};
		if(a[u]*a[v]<=0) {
			e[u].push_back(v);
			e[v].push_back(u);
		}
	}
	for(int i=1;i<=n;i++) if(a[i]<0) a[i]=-a[i];
	for(int i=1;i<=n;i++) if(!vis[i]) {
		dfs(i,0); ans+=f[i];
	}
	cout<<ans<<'\n';
}
int main() {
	ios::sync_with_stdio(0); cin.tie(0);
	for(cin>>T;T;T--) solve(); cout<<endl;
	return 0;
}
