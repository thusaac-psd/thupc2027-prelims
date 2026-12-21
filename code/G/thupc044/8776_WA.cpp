#include<bits/stdc++.h>
#define int long long
using namespace std;

const int M = 300010;
int n , m , d[M] , rm[M] , ans , s , l , q[M] , o[M] , fa[M];
struct ed{ int u , v , w; }e[M];
vector<int> to[M];
queue<int> qu;
int find(int x){ return fa[x] == x ? x : fa[x] = find(fa[x]); }

signed main(){
	// freopen("data.in" , "r" , stdin) , freopen("data.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>n>>m;
	for(int i = 0; i < m; ++i){
		cin>>e[i].u>>e[i].v>>e[i].w , ++d[e[i].u];
		to[e[i].v].emplace_back(e[i].u);
	}
	cin>>s>>l;
	for(int i = 0; i < l; ++i) cin>>q[i] , o[q[i]] = 1;
	for(int i = 1; i <= n; ++i) if(!d[i]) qu.push(i);
	while(!qu.empty()){
		int u = qu.front(); qu.pop();
		if(o[u]) continue;
		rm[u] = 1;
		for(auto v : to[u]) if(!--d[v]) qu.push(v);
	}
	sort(e , e + m , [](ed i , ed j){ return i.w > j.w; });
	for(int i = 1; i <= n; ++i) fa[i] = i;
	for(int i = 1; i < l; ++i) fa[q[i]] = q[0];
	for(int i = 0; i < m; ++i){
		int u = e[i].u , v = e[i].v , w = e[i].w;
		if(rm[u] || rm[v]) continue;
		u = find(u) , v = find(v);
		if(u == v) ans += w;
		else fa[u] = v;
	}
	cout<<ans<<'\n';

	return 0;
}