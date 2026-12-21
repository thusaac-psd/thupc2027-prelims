#include<bits/stdc++.h>
using namespace std;
const int N=2005,mod=1e9+7;
#define ll long long
int t,n,k,sum,cul[N],cc;
int u,v,w,dis[N][N],res,tin[N],dep[N],fa[15][N],tt[N],bit[N],tmr;
vector<int> g[N];
ll pw[N],c,ans,a[N];
void bfs(){
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) dis[i][j]=-1;
	queue<int> q;
	for(int i=1;i<=n;i++){
		q.push(i);dis[i][i]=0;
		while(!q.empty()){
			u=q.front();q.pop();
			for(int v:g[u]){
				if(dis[i][v]==-1){
					dis[i][v]=dis[i][u]+1;
					q.push(v);
				}
			}
		}
	}
}
void init(){
	pw[0]=1;
	for(int i=1;i<=2001;i++) pw[i]=pw[i-1]*2%mod;
}
bool check(int x,int y){
	if(a[x]!=a[y]) return (a[x]<a[y]);
	return x<y;
}
void dfs(int u){
	for(int v:g[u]){
		if(v==fa[0][u]) continue;
		fa[0][v]=u;dep[v]=dep[u]+1;
		dfs(v);
	}
}
void build(){
	dep[1]=1;
	dfs(1);
	for(int j=1;j<15;j++)
		for(int i=1;i<=n;i++)
			fa[j][i]=fa[j-1][fa[j-1][i]];
}
void dfs2(int u,int fa){
	tin[u]=++tmr;
	for(int v:g[u]) if(v!=fa) dfs2(v,u);
	tt[u]=tmr;
}
int kth(int x,int d){
	for(int j=0;j<15;j++) if(d>>j&1) x=fa[j][x];
	return x;
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	x=kth(x,dep[x]-dep[y]);
	if(x==y) return x;
	for(int j=14;j>=0;j++) if(fa[j][x]!=fa[j][y]){x=fa[j][x];y=fa[j][y];}
	return fa[0][x];
}
int ct(int x,int y,int d){
	int z=lca(x,y);
	if(d<=dep[x]-dep[z]) return kth(x,d);
	int st=(dep[y]-dep[z])-(d-dep[x]+dep[z]);
	if(st<0) st=0;
	if(st>dep[y]-dep[z]) st=dep[y]-dep[z];
	return kth(y,st);
}
int lowbit(int x){return x&(-x);}
void add(int x,int k){
	if(x<=0||x>n) return;
	while(x<=n){
		bit[x]+=k;
		x+=lowbit(x);
	}
}
int ask(int x){
	int res=0;
	while(x){
		res+=bit[x];
		x-=lowbit(x);
	}
	return res;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>t;
	init();
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++) g[i].clear(),dep[i]=tin[i]=tt[i]=bit[i]=0;
		for(int i=1;i<=n;i++)
			for(int j=0;j<14;j++) fa[j][i]=0;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++) cin>>a[i];
		bfs();
		build();
		ans=n;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(abs(a[i]-a[j])==dis[i][j]+k) ans++;
		if(k>0||(k&1)){cout<<ans<<'\n';continue;}
		c=(-k)/2;
		for(int i=1;i<=n;i++){
			sum=0;
			for(int j=1;j<=n;j++)
				if(a[j]-dis[i][j]==a[i]-2*c) cul[++sum]=j;
			sort(cul+1,cul+sum+1,check);
			tmr=0;dfs2(i,0);
			for(int j=1;j<=n;j++) bit[j]=0;
			for(int j=1;j<=sum;j++){
				if(!check(i,cul[j])) continue;
				res=ask(tin[cul[j]]);
				ans=(ans+pw[res]-1+mod)%mod;
				w=ct(cul[j],i,c);
				add(tin[w],1);
				add(tt[w]+1,-1);
				if(c>0){
					cc=ct(cul[j],i,c-1);
					add(tin[cc],-1);
					add(tt[cc]+1,1);
				}
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
} 