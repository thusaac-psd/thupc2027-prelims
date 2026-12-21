#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll const maxn=3.1e5;
ll n,m;
struct node{
	ll v,w;
};
vector<node>to[maxn+1];
vector<node>reto[maxn+1];
struct edge{
	ll u,v,w;
};
edge ed[maxn+1];
ll s,l;
ll at[maxn+1];
ll a[maxn+1];
ll b[maxn+1];
ll c[maxn+1];
namespace DSU{
	ll fa[maxn+1];
	ll siz[maxn+1];
	inline ll find(ll a){
		return fa[a]==a?a:fa[a]=find(fa[a]);
	}
	void merge(ll u,ll v){
		u=find(u),v=find(v);
		if(u==v){
			return;
		}
		if(siz[u]<siz[v]){
			swap(u,v);
		}
		fa[v]=u;
		siz[u]+=siz[v];
	}
}
using namespace DSU;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>m;
	for(ll i=1;i<=m;i++){
		ll u,v,w;
		cin>>u>>v>>w;
		ed[i]={u,v,w};
		to[u].push_back({v,w});
		reto[v].push_back({u,w});
	}
	cin>>s>>l;
	for(ll i=1;i<=l;i++){
		cin>>at[i];
		b[at[i]]=c[at[i]]=1;
	}
	queue<ll>qu;
	a[s]=1;
	qu.push(s);
	while(!qu.empty()){
		ll u=qu.front();
		qu.pop();
		for(auto [v,w]:to[u]){
			if(!a[v]){
				a[v]=1;
				qu.push(v);
			}
		}
	}
	for(ll i=1;i<=l;i++){
		b[at[i]]=1;
		qu.push(at[i]);
	}
	while(!qu.empty()){
		ll u=qu.front();
		qu.pop();
		for(auto [v,w]:reto[u]){
			if(!b[v]){
				b[v]=1;
				qu.push(v);
			}
		}
	}
	vector<edge>vt;
	for(ll i=1;i<=m;i++){
		auto [u,v,w]=ed[i];
		if(!a[u]||!b[v]){
			continue;
		}
		if(c[u]){
			u=n+1;
		}
		if(c[v]){
			v=n+1;
		}
		vt.push_back({u,v,w});
	}
	sort(vt.begin(),vt.end(),[](auto a,auto b){
		return a.w>b.w;
	});
	for(ll i=1;i<=n+1;i++){
		fa[i]=i,siz[i]=1;
	}
	ll ans=0;
	for(auto [u,v,w]:vt){
		if(find(u)!=find(v)){
			merge(u,v);
		}
		else{
			ans+=w;
		}
	}
	cout<<ans;
	
	
	
	return 0;
}