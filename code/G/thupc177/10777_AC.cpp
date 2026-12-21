#include<bits/stdc++.h>
// #define int long long
// #pragma GCC optimize(3,"Ofast","inline")
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define ll long long
#define bint __int128
#define ull unsigned long long
#define uint unsigned int
#define ld double
#define PII pair<int,int>
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
#define umap unordered_map
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define cl(f,x) memset(f,x,sizeof(f))
#define pcnt(x) __builtin_popcount(x)
#define lg(x) (31-__builtin_clz(x))
using namespace std;
void file_IO() {
	freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);
}
bool M1;
const int INF=0x3f3f3f3f;
const ll INFLL=0x3f3f3f3f3f3f3f3f;
const ld eps=1e-9;
const int N=3e5+5;
int head[N],rhead[N],len,rlen;
struct node {
	int to,nxt;
}; node edge[N],redge[N];
void add_edge(int u,int v) {
	edge[++len]={v,head[u]}; head[u]=len;
}
void radd_edge(int u,int v) {
	redge[++rlen]={v,rhead[u]}; rhead[u]=rlen;
}
int a[N],b[N],c[N],s,k;
bool f[N],g[N];
vector<int> vec;
int fa[N];
int find(int x) {
	if(fa[x]!=x)
		fa[x]=find(fa[x]);
	return fa[x];
}
void bfs() {
	queue<int> q;
	q.push(s); f[s]=true;
	while(!q.empty()) {
		int u=q.front(); q.pop();
		for(int i=head[u];i;i=edge[i].nxt) {
			int v=edge[i].to;
			if(!f[v])
				q.push(v),f[v]=true;
		}
	}
}
void rbfs() {
	queue<int> q;
	for(auto x:vec)
		q.push(x),g[x]=true;
	while(!q.empty()) {
		int u=q.front(); q.pop();
		for(int i=rhead[u];i;i=redge[i].nxt) {
			int v=redge[i].to;
			if(!g[v])
				q.push(v),g[v]=true;
		}
	}
}
vector<tuple<int,int,int>> e;
ll kruskal() {
	sort(e.begin(),e.end(),greater<tuple<int,int,int>>());
	ll tot=0;
	for(auto x:e) {
		int u=find(get<1>(x)),v=find(get<2>(x)),w=get<0>(x);
		if(u!=v)
			fa[u]=v,tot+=w;
	}
	return tot;
}
bool used[N];
void solve() {
	int n,m;
	scanf("%d%d",&n,&m);
	rep(i,1,m)
		scanf("%d%d%d",&a[i],&b[i],&c[i]),add_edge(a[i],b[i]),radd_edge(b[i],a[i]);
	scanf("%d%d",&s,&k);
	while(k--) {
		int x;
		scanf("%d",&x);
		used[x]=true;
		vec.push_back(x);
	}
	bfs(); rbfs();
	ll tot=0;
	rep(i,1,n+1)
		fa[i]=i;
	rep(i,1,m) {
		if(f[a[i]]&&g[b[i]]) {
			int u=used[a[i]]? n+1:a[i],v=used[b[i]]? n+1:b[i];
			tot+=c[i];
			// debug("get (%d,%d,%d)\n",u,v,c[i]);
			e.push_back(make_tuple(c[i],u,v));
		}
	}
	printf("%lld\n",tot-kruskal());
}
bool M2;
// g++ G.cpp -std=c++14 -Wall -O2 -o G
signed main() {
	// file_IO();
	int testcase=1;
	// scanf("%d",&testcase);
	while(testcase--)
		solve();
	debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
	debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
	return 0;
}