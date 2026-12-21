#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=300005;
const int inf=1000000005;
int n,m,s,L,ed[N],ff[N],vs[N],sv[N];ll ans;queue<int>q;
vector<pair<int,int> >e[N],g[N];
struct Edge{
	int u,v,w;
	bool operator < (const Edge &a) const { return w>a.w; }
};vector<Edge>E;
inline int find(int x){ return ff[x]==x?x:ff[x]=find(ff[x]); }
int main(){
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v,w; cin>>u>>v>>w;
		e[u].emplace_back(v,w);
		g[v].emplace_back(u,w);
	}
	cin>>s>>L;
	while(L--){int t;cin>>t;ed[t]=1;E.emplace_back(Edge{t,n+1,inf});}
	q.emplace(1);vs[1]=1;
	while(!q.empty()){
		int u=q.front(); q.pop();
		for(auto [v,w]:e[u])if(!vs[v])vs[v]=1,q.emplace(v);	
	}
	for(int i=1;i<=n;i++) if(ed[i]) sv[i]=1,q.emplace(i);
	while(!q.empty()){
		int u=q.front(); q.pop();
		for(auto [v,w]:g[u])if(!sv[v])sv[v]=1,q.emplace(v);	
	}
	for(int u=1;u<=n;u++)for(auto [v,w]:e[u])if(vs[u]&&sv[v])E.emplace_back(Edge{u,v,w});
	sort(E.begin(),E.end());
	for(int i=1;i<=n+1;i++) ff[i]=i;
	for(auto [x,y,w]:E) if(find(x)^find(y)) ff[find(y)]=find(x); else ans+=w;
	cout<<ans<<'\n';
	return 0;
}