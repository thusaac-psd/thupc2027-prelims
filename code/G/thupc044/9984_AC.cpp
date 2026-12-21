// https://www.luogu.com.cn/record/245456095
#include<bits/stdc++.h>
#define All(X) X.begin() , X.end()
#define int long long
#define E emplace_back
using namespace std;

const int M = 300010;
int n , m , d[M] , rm[M] , ans , s , l , q[M] , o[M] , fa[M];
struct ed{ int u , v , w; }e[M];
vector<int> to[M] , to_[M];
queue<int> qu;
int find(int x){ return fa[x] == x ? x : fa[x] = find(fa[x]); }
int c1[M] , c2[M];

signed main(){
	// freopen("data.in" , "r" , stdin) , freopen("data.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>n>>m;
	for(int i = 0 , u , v , w; i < m; ++i)
		cin>>u>>v>>w , e[i] = {u , v , w} , to[u].E(v) , to_[v].E(u);
	cin>>s>>l;
	for(int i = 0; i < l; ++i) cin>>q[i] , o[q[i]] = 1;
	qu.push(s) , c1[s] = 1;
	while(!qu.empty()){
		int u = qu.front(); qu.pop();
		for(int v : to[u]) if(!c1[v]) c1[v] = 1 , qu.push(v);
	}
	for(int i = 0; i < l; ++i) qu.push(q[i]) , c2[q[i]] = 1;
	while(!qu.empty()){
		int u = qu.front(); qu.pop();
		for(int v : to_[u]) if(!c2[v]) c2[v] = 1 , qu.push(v);
	}
	sort(e , e + m , [](ed i , ed j){ return i.w > j.w; });
	for(int i = 1; i <= n; ++i) fa[i] = i;
	for(int i = 1; i < l; ++i) fa[q[i]] = q[0]; //
	for(int i = 0; i < m; ++i){
		int u = e[i].u , v = e[i].v , w = e[i].w;
		if(!c1[u] || !c1[v] || !c2[u] || !c2[v]) continue;
		// if(!o_[in[u]] || !o_[in[v]]) continue;
		u = find(u) , v = find(v);
		if(u == v) ans += w;
		else fa[u] = v;
	}
	cout<<ans<<'\n';

	return 0;
}