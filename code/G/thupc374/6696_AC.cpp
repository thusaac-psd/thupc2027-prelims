#include<bits/stdc++.h>
#define ffor(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;

const int MAXN=3e5+10;

int n,m,s,qc,vis1[MAXN],vis2[MAXN],fa[MAXN],u[MAXN],v[MAXN],w[MAXN];
vector<int> G[MAXN],g[MAXN],Q;

int find(int k) {return (fa[k]==k)?k:(fa[k]=find(fa[k]));}
struct Edge {int u,v,w;};
bool operator <(Edge A,Edge B) {
	return A.w>B.w;
}

void dfs1(int u) {
	if(vis1[u]) return ;
	vis1[u]=1;
	for(auto v:G[u]) dfs1(v);
	return ;	
}
void dfs2(int u) {
	if(vis2[u]) return ;
	vis2[u]=1;
	for(auto v:g[u]) dfs2(v);
	return ;	
}
int main() {
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	ffor(i,1,m) cin>>u[i]>>v[i]>>w[i];
	cin>>s>>qc;
	ffor(i,1,qc) {
		int q;
		cin>>q,Q.push_back(q);
		G[q].push_back(n+1),g[n+1].push_back(q);
	}
	ffor(i,1,m) G[u[i]].push_back(v[i]),g[v[i]].push_back(u[i]);
	ffor(i,1,n+1) fa[i]=i;
	dfs1(s),dfs2(n+1);
	vector<Edge> e;
	long long ans=0;
	ffor(i,1,m) if(vis1[u[i]]&&vis2[v[i]]) ans+=w[i],e.push_back({u[i],v[i],w[i]});
	sort(e.begin(),e.end());
	for(auto q:Q) fa[q]=n+1;
	for(auto ed:e) {
		int u=ed.u,v=ed.v,w=ed.w;
		u=find(u),v=find(v);
		if(u==v) continue ;
		fa[u]=v,ans-=w;	
	}
	cout<<ans;
	return 0;
}
