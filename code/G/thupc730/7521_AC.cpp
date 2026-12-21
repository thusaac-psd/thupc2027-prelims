#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 3e5+5,M = 3e5+5;
int n,m;
struct Edge{
	int u,v;
	ll w;
	bool operator <(const Edge& b)const{
		return w>b.w;
	}
}e[M],ve[M];
int head1[N],head2[N],to[M<<1],nxt[M<<1],cnt;
void add(int head[],int u,int v){nxt[++cnt] = head[u],to[cnt] = v,head[u] = cnt;}
int qu[N],q[N];
bool vis1[N],vis2[N];
struct DSU{
	int fa[N],sz[N];
	void init(){for(int i = 0;i<=n;i++) fa[i] = i,sz[i] = 1;}
	int find(int x){return fa[x] = fa[x]==x?x:find(fa[x]);}
	bool merge(int x,int y){
		x = find(x),y = find(y);
		if(x==y) return false;
		if(sz[x]<sz[y]) swap(x,y);
		fa[y] = x;
		sz[x]+=sz[y];
		return true;
	}
}ds;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n >> m;
	for(int i = 1,u,v,w;i<=m;i++){
		cin >> u >> v >> w;
		e[i] = {u,v,w};
		add(head1,u,v),add(head2,v,u);
	}
	int s,l;
	cin >> s >> l;
	for(int i = 1;i<=l;i++) cin >> q[i];
	int h = 0,t = 0;
	vis1[s] = true;
	qu[t++] = s;
	while(h<t){
		int u = qu[h++];
		for(int e = head1[u],v;e;e = nxt[e]){
			v = to[e];
			if(vis1[v]) continue;
			vis1[v] = true;
			qu[t++] = v;
		}
	}
	h = t = 0;
	for(int i = 1;i<=l;i++){
		vis2[q[i]] = true;
		qu[t++] = q[i];
	}
	while(h<t){
		int u = qu[h++];
		for(int e = head2[u],v;e;e = nxt[e]){
			v = to[e];
			if(vis2[v]) continue;
			vis2[v] = true;
			qu[t++] = v;
		}
	}
	int vcnt = 0;
	for(int i = 1;i<=m;i++){
		if(vis1[e[i].u]&&vis2[e[i].v]){
			ve[++vcnt] = e[i];
		}
	}
	ds.init();
	for(int i = 1;i<=l;i++) ds.merge(0,q[i]);
	sort(ve+1,ve+vcnt+1);
	ll ans = 0;
	for(int i = 1;i<=vcnt;i++){
		if(!ds.merge(ve[i].u,ve[i].v)){
			ans+=ve[i].w;
		}
	}
	cout << ans;
	return 0;
}