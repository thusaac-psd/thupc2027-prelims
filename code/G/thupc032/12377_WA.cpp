#include <bits/stdc++.h>
using namespace std;
namespace yhy{
	#define int long long
	const int MAXN=3e5+5;
	int n,m;
	struct node{ int to,id;};
	struct edge{ int u,v,val,flag;}Side[MAXN+5];
	
	vector<node> G[2][MAXN+5];

	int s;
	int len;
	vector<int> vt;

	bool vis[2][MAXN+5];

	class dsu{

		public:
			int fa[MAXN+5];
			int val[MAXN+5];
			inline void Init() {
				for(int i=1;i<=m;i++){ fa[i]=i; val[i]=Side[i].val; } 
			}
			inline int GF(int x) {
				if(fa[x]==x) return x;
				return x=GF(fa[x]);
			}
			inline void Merge(int x,int y) {
				x=GF(x),y=GF(y);
				if(x==y) return ;
				fa[y]=x; val[x]=min(val[x],val[y]);
			}
	}bcj;
	inline void dfs(int u,int opt) {
		if(vis[opt][u]) return ;
		vis[opt][u]=1;
		for(auto k:G[opt][u]) {
			if(vis[opt][k.to]) continue;
			dfs(k.to,opt);
		}
	}
	inline bool check(int x){ return (vis[0][x] && vis[1][x]); }
	multiset<int> st;
	int main() {
		cin>>n>>m;
		for(int i=1;i<=m;i++) {
			int u,v,val; cin>>u>>v>>val;
			Side[i]={u,v,val,0};
			G[0][u].push_back({v,i});
			G[1][v].push_back({u,i});
		}
		bcj.Init();
		cin>>s>>len;
		dfs(s,0);
		for(int i=1;i<=len;i++) {
			int u; cin>>u;
			vt.push_back(u);
			dfs(u,1);
		}
		// for(int i=1;i<=n;i++) {
		// 	cout<<vis[0][i]<<" "<<vis[1][i]<<'\n';
		// }
		for(int i=1;i<=m;i++) {
			int u=Side[i].u,v=Side[i].v;
			if(check(u) && check(v)) Side[i].flag=1;
		}
		for(int i=1;i<=n;i++) {
			if(!check(i)) continue;
			int flag=1;
			int x=0,y=0;
			for(auto v:G[0][i]) {
				if(!Side[v.id].flag) continue;
				if(x){ flag=0; break;}
				x=v.id;
			}
			for(auto v:G[1][i]) {
				if(!Side[v.id].flag) continue;
				if(y){ flag=0; break;}
				y=v.id;
			}
			if(!flag) continue;
			if(!x || !y) continue;
			if(Side[x].v==Side[y].u) continue;
			if(Side[x].flag && Side[y].flag) {
				bcj.Merge(x,y);
			}
		}
		// for(int i=1;i<=m;i++) {
		// 	cout<<Side[i].flag<<' ';
		// }
		int ans=0;
		for(int i=1;i<=m;i++) {
			if(!Side[i].flag) continue;
			if(bcj.GF(i)!=i) continue;
			st.insert(bcj.val[i]);
			ans+=bcj.val[i];
		}
		if(st.size()<=1) { cout<<0<<'\n'; }
		else cout<<ans-((*--st.end()))<<'\n';
		return 0;
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	yhy::main();
	return 0;    
}
/*
7 7
1 2 1
2 3 2
3 4 3
4 5 4
5 2 5
3 6 6
5 7 7
1 2
6 7
*/