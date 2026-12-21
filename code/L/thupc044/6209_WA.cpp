// https://www.luogu.com.cn/record/257348598
#include<bits/stdc++.h>
#define int long long
#define R(X) memset(X , 0 , sizeof(X))
#define E emplace_back
using namespace std;

const int M = 4010 , P = 1e9+7;
int T , n , k , m , rw , a[M] , ans , p2[M];
vector<int> to[M];

int dfn[M] , dep[M] , fa[M] , md[M] , son[M] , top[M] , dc , rnk[M] , atp[M] , anc[M][12];
void dfs1(int u){
	md[u] = 1 , anc[u][0] = fa[u];
	for(int i = 1; i < 12; ++i) anc[u][i] = anc[anc[u][i - 1]][i - 1];
	for(int v : to[u]) if(v != fa[u]){
		fa[v] = u , dep[v] = dep[u] + 1 , dfs1(v) , md[u] = max(md[u] , md[v] + 1);
		if(md[v] > md[son[u]]) son[u] = v;
	}
}
void dfs2(int u , int tp){
	top[u] = tp , dfn[u] = ++dc , rnk[dc] = u;
	if(son[u]) dfs2(son[u] , tp);
	for(int v : to[u]) if(v != fa[u] && v != son[u]) dfs2(v , v);
	if(u != tp) return ;
	for(int i = 0 , p = u; top[rnk[dfn[u] + i]] == u; ++i , p = fa[p]) atp[dfn[u] + i] = p;
}
int qry(int x , int d){
	if(!d) return x;
	int lw = 31 - __builtin_clz(d) , u = anc[x][lw];
	int du = dfn[u] - dfn[top[u]] , dq = d - (1 << lw);
	if(dq <= du) return rnk[dfn[u] - dq];
	else return ans = atp[dfn[top[u]] + dq - du];
}

void sol0(int rt){
	for(int i = 1; i < rt; ++i)
		if(abs(a[i] - rw) == dep[i] + k) (++ans) %= P;
}
void sol1(int rt , int u , int c){
	if(dep[u] == a[u] - rw && u != rt) (ans += p2[c++]) %= P;
	for(int v : to[u]) if(v != fa[u]) sol1(rt , v , c);
}
int val[M];
void calc(int u , int s){
	int c = 0;
	for(int v : to[u]) if(v != fa[u]) c += val[v];
	(ans += p2[s] * (p2[c] - 1)) %= P;
	for(int v : to[u]) if(v != fa[u]) calc(v , s + c - val[v]);
}
void sol2(int rt){
	for(int i = 1; i <= n; ++i) val[i] = 0;
	for(int i = 1; i <= n; ++i) if(a[i] >= rw && a[i] - rw == dep[i] + k){
		if(a[i] == rw && i < rt) continue;
		++val[qry(i , m - 1)];
	}
	calc(rt , 0);
}

signed main(){
	p2[0] = 1;
	for(int i = 1; i < M; ++i) p2[i] = p2[i - 1] * 2 % P;
	// freopen("data.in" , "r" , stdin) , freopen("data.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>T;
	while(T--){
		cin>>n>>k , ans = n , m = -k / 2;
		for(int i = 1 , u , v; i < n; ++i) cin>>u>>v , to[u].E(v) , to[v].E(u);
		for(int i = 1; i <= n; ++i) cin>>a[i];
		for(int i = 1; i <= n; ++i){
			R(dep) , R(fa) , R(md) , R(son) , R(atp) , dc = 0;
			dfs1(i) , dfs2(i , i) , rw = a[i];
			if(k > 0 || (k & 1)) sol0(i);
			else if(!k) sol1(i , i , 0);
			else sol2(i);
		}
		cout<<ans<<'\n';
		for(int i = 1; i <= n; ++i) to[i].clear();
	}

	return 0;
}