#include<bits/stdc++.h>
#pragma GCC optimize("-Ofast,unroll-loops")
using namespace std;
typedef long long ll;
const int N=6e5+5;
int n,m,rt,cnt,h[N],to[N],ed[N],vis[N],f[N];
ll ans,sum[N],tv[N];
struct node{
	int next,to,v;
}a[N];
void add(int x,int y,int v){
	a[++cnt]={h[x],y,v};
	h[x]=cnt;
}
struct edge{
	int x;
	ll v;
	bool operator<(const edge &c)const{
		return v>c.v;
	}
};
priority_queue<edge> q[N];
struct dsu{
	int fa[N],d[N];
	void clear(){
		for(int i=1;i<=n;i++)fa[i]=i,d[i]=0;
	}
	inline int getfa(int x){return fa[x]==x?x:fa[x]=getfa(fa[x]);}
	inline int mer(int x,int y){
		x=getfa(x);y=getfa(y);
		if(x==y)return 0;
		if(d[x]>d[y]) swap(x,y);fa[x]=y,d[y]+=(d[x]==d[y]);
		return 1;
	}
}f1,f2;
void mer(int x,int y){
	f1.mer(x,y);
	if(q[x].size()>q[y].size()){
		swap(q[x],q[y]);
		swap(sum[x],sum[y]);
	}
	while(q[x].size()){
		auto v=q[x].top();
		q[x].pop();
		v.v+=sum[x]-sum[y];
		q[y].push(v);
	}
}
void dfs(int x,int f){
	vis[x]=1;
	for(int i=h[x];i;i=a[i].next){
		if(vis[a[i].to]||(i&1)!=f)continue;
		dfs(a[i].to,f);
	}
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int x,y,v;
		cin>>x>>y>>v;
		add(x,y,v);
		add(y,x,v);
	}
	int k;
	cin>>rt>>k;
	dfs(rt,1);
	for(int i=1;i<=n;i++){
		swap(vis[i],f[i]);
	}
	while(k--){
		int x;
		cin>>x;
		ed[x]=1;
		if(!vis[x]) dfs(x,0);
	}
	for(int i=1;i<=n;i++)f[i]&=vis[i];
	for(int i=1;i<=n;i++){
		if(!f[i])continue;
		for(int j=h[i];j;j=a[j].next){
			if((j&1)&&f[a[j].to]){
				q[i].push({a[j].to,-a[j].v});
				q[a[j].to].push({i,-a[j].v});
				ans+=a[j].v;
			}
		}
	}
	f1.clear();
	f2.clear();
	for(int i=1;i<=n;i++){
		if(ed[i]||!f[i]||q[i].empty())continue;
		to[i]=f1.getfa(q[i].top().x);
		tv[i]=q[i].top().v+sum[i];
		ans+=tv[i];
		q[i].pop();
		if(f2.mer(i,to[i]))continue;
		int p=to[i];
		sum[i]-=tv[i];
		while(p!=i){
			sum[p]-=tv[p];
			mer(p,i);
			p=to[p];
		}
		i--;
	}
	cout<<ans;
	return 0;
}