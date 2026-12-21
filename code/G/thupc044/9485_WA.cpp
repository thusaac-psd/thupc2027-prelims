// https://www.luogu.com.cn/record/245456095
#include<bits/stdc++.h>
#define All(X) X.begin() , X.end()
#define int long long
#define E emplace_back
using namespace std;

const int M = 300010;
int n , m , d[M] , rm[M] , ans , s , l , q[M] , o[M] , fa[M];
struct ed{ int u , v , w; }e[M];
vector<int> bk[M] , to[M] , to_[M];
queue<int> qu;
int find(int x){ return fa[x] == x ? x : fa[x] = find(fa[x]); }

int dn[M] , lo[M] , dc;

int c , o_[M] , st[M] , z , in[M] , ch[M];
void tarjan(int u){
	dn[u] = lo[u] = ++dc , st[++z] = u , ch[u] = 1;
	for(int v : to[u])
		if(!dn[v]) tarjan(v) , lo[u] = min(lo[u] , lo[v]);
		else if(ch[v]) lo[u] = min(lo[u] , dn[v]);
	if(dn[u] != lo[u]) return ;
	++c;
	do ch[st[z]] = 0 , in[st[z]] = c , o_[c] |= o[st[z]];
	while(st[z--] != u);
}

signed main(){
	// freopen("data.in" , "r" , stdin) , freopen("data.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>n>>m;
	for(int i = 0 , u , v , w; i < m; ++i){
		cin>>u>>v>>w , e[i] = {u , v , w};
		bk[v].E(u) , to[u].E(v);
	}
	cin>>s>>l;
	for(int i = 0; i < l; ++i) cin>>q[i] , o[q[i]] = 1;
	for(int i = 1; i <= n; ++i) if(!dn[i]) tarjan(i);
	for(int i = 1; i <= n; ++i) for(int j : to[i])
		if(in[j] != in[i]) to_[in[j]].E(in[i]);
	for(int i = 1; i <= c; ++i){
		sort(All(to_[i])) , to_[i].resize(unique(All(to_[i])) - to_[i].begin());
		for(int j : to_[i]) ++d[j];
	}
	for(int i = 1; i <= c; ++i) if(!d[i]) qu.push(i);
	while(!qu.empty()){
		int u = qu.front(); qu.pop();
		for(int v : to_[u]){
			o_[v] |= o_[u];
			if(!--d[v]) qu.push(v);
		}
	}
	sort(e , e + m , [](ed i , ed j){ return i.w > j.w; });
	for(int i = 1; i <= n; ++i) fa[i] = i;
	for(int i = 1; i < l; ++i) fa[q[i]] = q[0];
	for(int i = 0; i < m; ++i){
		int u = e[i].u , v = e[i].v , w = e[i].w;
		if(!o_[in[u]] || !o_[in[v]]) continue;
		u = find(u) , v = find(v);
		if(u == v) ans += w;
		else fa[u] = v;
	}
	cout<<ans<<'\n';

	return 0;
}