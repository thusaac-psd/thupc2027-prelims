#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 2e6+6;

int n,a[N],cur;
vector<int> g[N];
int vis[N],ls[N],tot;
vector<int> p[N];

int bit[N],dfn[N],sz[N],tim;

void dfs(int u,int fa){
	dfn[u]=++tim;
	sz[u]=1;
	for (auto v : g[u]){
		if (v^fa) dfs(v,u),sz[u]+=sz[v];
	}
}

void M(int p,int v){
	while (p<=n){
		bit[p]+=v;
		p+=p&-p;
	}
}

int Q(int p){
	int res=0;
	while (p){
		res+=bit[p];
		p-=p&-p;
	}
	return res;
}

bool hs(int u,int v){
	if (Q(dfn[v])-Q(dfn[v]-1)) return 0;
	if (dfn[u]<dfn[v]){
		return Q(dfn[v]+sz[v]-1)-Q(dfn[v]-1)>0;
	}
	else{
		return Q(n)-(Q(dfn[u]+sz[u]-1)-Q(dfn[u-1]))>0;
	}
}

void add(int u){
	vis[u]=1;
	cur++;
	for (auto v : g[u]){
		if (vis[v]) cur--;
	}
}

void del(int u){
	vis[u]=0;
	cur--;
	for (auto v : g[u]){
		if (vis[v]) cur++;
	}
}

void dfs2(int u,int fa){
//	cout<<u<<","<<fa<<endl;
	for (auto v : g[u]){
		if (v!=fa && !vis[v] && hs(u,v)){
			add(v);
			dfs2(v,u);
		}
	}
}

void upd(int u){
//	cout<<"upd "<<u<<endl; 
	if (vis[u]) del(u);
	M(dfn[u],1);
	dfs2(u,0);
}

void solve(){
	cin>>n;
	tot=cur=tim=0;
	cur=1;
	for (int i=1; i<=n+2; i++){
		bit[i]=0;
		p[i].clear();
	}
	ls[++tot]=0;
	for (int i=1; i<=n; i++){
		cin>>a[i];
		g[i].clear();
		vis[i]=0;
		ls[++tot]=a[i]; 
	}
	for (int i=1; i<n; i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	sort(ls+1,ls+1+tot);
	tot=unique(ls+1,ls+1+tot)-ls-1;
	for (int i=1; i<=n; i++){
		a[i]=lower_bound(ls+1,ls+1+tot,a[i])-ls;
		if (ls[a[i]]) p[a[i]].push_back(i);
	}
	int fr=0;
	ll ans=0;
	for (int i=tot; i; i--){
		if (ls[i]<0) break;
		if (fr) ans+=1ll*cur*(fr-ls[i]);
		for (auto u : p[i]) upd(u);
	//	cout<<cur<<endl;
		fr=ls[i];
	}
	cur=1;
	for (int i=1; i<=n+2; i++){
		vis[i]=bit[i]=0;
	}
	fr=0;
	for (int i=1; i<=tot; i++){
		//cout<<"?"<<endl;
		if (ls[i]>0) break;
		if (fr) ans+=1ll*cur*(ls[i]-fr);
		for (auto u : p[i]) upd(u);
		fr=ls[i];
	}
	cout<<ans<<"\n";
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t;
	cin>>t;
	while (t--){
		solve();
	}
	return 0;
}

/*
どんなに遠く見える夢も
いつか必ず掴んで見せる
一人心に誓うのさ
*/
