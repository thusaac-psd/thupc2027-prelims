#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pint;
const int N=5e5+114,Inf=0x3f3f3f3f3f3f3f3f;
struct Edge{
	int v,w,o;
	Edge(){}
	Edge(int v_,int w_,int o_):v(v_),w(w_),o(o_){}
};
vector<Edge> G[N];
vector<Edge> tmp[N];
int vis[N],n,m;
void rev(){
	for(int i=1;i<=n;++i) tmp[i].clear();
	for(int i=1;i<=n;++i){
		for(Edge e:G[i]) tmp[e.v].push_back(Edge(i,e.w,e.o));
	}
	for(int i=1;i<=n;++i) G[i]=tmp[i];
}
void dfs1(int u,int _){
	vis[u]=1;
	for(Edge& e:G[u]){
		int v=e.v,&o=e.o;
		o|=_;
		if(!vis[v]){
			dfs1(v,_);
		}
	}
}
int s,t,q[N],l;
int fa[N];
int getfa(int u){return u==fa[u]?u:fa[u]=getfa(fa[u]);}
bool mer(int u,int v){
	u=getfa(u);
	v=getfa(v);
	if(u==v) return 0;
	fa[v]=u;
	return 1;
}
struct E2{
	int u,v,w;
	E2(){}
	E2(int u_,int v_,int w_):u(u_),v(v_),w(w_){}
};
signed main(){
	std::ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m;
	int ans=0;
	while(m--){
		int u,v,w;
		cin >> u >> v >> w;
		G[u].push_back(Edge(v,w,0));
	}
	t=++n;
	cin >> s >> l;
	for(int i=1;i<=l;++i) cin >> q[i];
	for(int i=1;i<=l;++i) G[q[i]].push_back(Edge(t,Inf,0));
	G[t].push_back(Edge(s,0,0));
	memset(vis,0,sizeof(vis));
	dfs1(s,1);
	rev();
	memset(vis,0,sizeof(vis));
	for(int i=1;i<=l;++i){
		if(!vis[q[i]]) dfs1(q[i],2);
	}
	rev();
//	for(int i=1;i<=n;++i){
//		for(Edge e:G[i]){
//			cout << i << " " << e.v << " " << e.w << " " << e.o << endl;
//		}
//	}
	for(int i=1;i<=n;++i) fa[i]=i;
	for(int i=1;i<=l;++i){
		mer(q[i],t);
	}
	vector<E2> v;
	for(int i=1;i<=n;++i){
		for(Edge e:G[i]){
			if(e.o==3){
				if(e.w!=Inf) ans+=e.w;
				v.push_back(E2(i,e.v,e.w));
			}
		}
	}
	sort(v.begin(),v.end(),[](E2 x,E2 y)->bool{return x.w>y.w;});
	for(E2 x:v){
		int u=x.u,v=x.v;
		if(mer(u,v)) ans-=x.w;
	}
	cout << ans << '\n';
	return 0;
}