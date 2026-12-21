#include <bits/stdc++.h>
#include <bits/extc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define il inline 
#define pb push_back
#define sz(x) (int((x).size()))
using namespace std;
using ll=long long;
const int N=3e5+5;
int n,m,s,k,t[N];
bool bz[N],vis[N],de[N];
vector<int> e[N],ei[N];
array<int,3> g[N];
int que[N];
int fa[N];
int find(int u) {
	return fa[u]<0?u:fa[u]=find(fa[u]);
}
il void mer(int u,int v) {
	u=find(u),v=find(v);
	if(u==v) return ;
	fa[u]=v;
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin>>n>>m;
	fo(i,1,m) {
		int u,v,w;
		cin>>u>>v>>w;
		g[i]={u,v,w};
		e[u].pb(v);
		ei[v].pb(u);
	}
	cin>>s>>k;
	fo(i,1,k) cin>>t[i];
	{
		int *l=que,*r=que;
		fo(i,1,k) bz[t[i]]=1,*r++=t[i];
		for(; l!=r; ++l) {
			int u=*l;
			for(auto v : ei[u]) if(!bz[v]) {
				bz[v]=1;
				*r++=v;
			}
		}
	}
	{
		int *l=que,*r=que;
		vis[s]=1,*r++=s;
		for(; l!=r; ++l) {
			int u=*l;
			for(auto v : e[u]) if(!vis[v]) vis[v]=1,*r++=v;
		}
	}
	fo(i,1,n) if(!vis[i]||!bz[i]) de[i]=1;
	memset(fa,-1,sizeof(fa));
	fo(i,1,k) mer(t[i],t[1]);
	sort(g+1,g+m+1,[](auto x,auto y) { return x[2]>y[2]; });
	ll sum=0;
	fo(i,1,m) {
		auto [u,v,w]=g[i];
		if(de[u]||de[v]) continue;
		if(find(u)==find(v)) {
			sum+=w;
			continue;
		}
		mer(u,v);
	}
	cout<<sum<<'\n';
	return 0;
}