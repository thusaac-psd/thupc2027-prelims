#include<algorithm>
#include<iostream>
#include<numeric>
#include<vector>
using namespace std;
struct edge{int x,y,w;};
vector<char>reach(const vector<vector<int>>&g,vector<int>q){
	vector<char>seen(g.size());
	for(int u:q)seen[u]=true;
	for(size_t i=0;i<q.size();++i){
		for(int v:g[q[i]])if(!seen[v]){
			seen[v]=true;
			q.push_back(v);
		}
	}
	return seen;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n,m;
	cin>>n>>m;
	vector<vector<int>>g(n),rev(n);
	vector<edge>e(m);
	for(auto&[u,v,w]:e){
		cin>>u>>v>>w;
		--u;--v;
		g[u].push_back(v);
		rev[v].push_back(u);
	}
	int s,k;
	cin>>s>>k;
	vector<int>q(k),par(n),sz(n,1);
	for(int&u:q){cin>>u;--u;}
	auto a=reach(g,{s-1}),b=reach(rev,q);
	iota(par.begin(),par.end(),0);
	auto root=[&](int u){
		while(par[u]!=u){par[u]=par[par[u]];u=par[u];}
		return u;
	};
	for(int u:q)par[u]=q[0];
	sort(e.begin(),e.end(),[](edge x,edge y){return x.w>y.w;});
	long long ans=0;
	for(auto[u,v,w]:e)if(a[u]&&b[v]){
		u=root(u);v=root(v);
		if(u==v)ans+=w;
		else{
			if(sz[u]>sz[v])swap(u,v);
			par[u]=v;sz[v]+=sz[u];
		}
	}
	cout<<ans<<'\n';
}