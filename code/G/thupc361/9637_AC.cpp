#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pii pair<int,int>
#define pb push_back
#define mkp make_pair
const int N=3e5+5;
int n,m,ok[N],ed[N],d0[N],d1[N],vis0[N],vis1[N],fa[N];
vector<pii>E[2][N];
ll ans;
queue<int>que;
struct edge{int u,v,w;}e[N];
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
void solve(int d[],int op,int vis[]){
	for(int i=1;i<=n;i++)if(d[i])que.push(i);
	while(!que.empty()){
		int u=que.front();que.pop();
		// cout<<u<<' ';
		for(auto [v,id]:E[op][u]){
			vis[id]=1;
			if(!d[v])d[v]=1,que.push(v);
		}
	}//cout<<op<<"gaga\n";
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1,u,v,w;i<=m;i++){
		scanf("%d%d%d",&u,&v,&w);
		E[0][u].pb(mkp(v,i));
		E[1][v].pb(mkp(u,i));
		e[i]=edge{u,v,w};
	}int s,l,mm=0;
	scanf("%d%d",&s,&l);d0[s]=1;
	for(int i=1;i<=l;i++){scanf("%d",&ed[i]);ok[ed[i]]=d1[ed[i]]=1;}
	solve(d0,0,vis0);solve(d1,1,vis1);
	for(int i=1;i<=m;i++)
		if(vis0[i]&&vis1[i])e[++mm]=e[i];
	m=mm;
	for(int i=1;i<=n+1;i++)fa[i]=i;
	sort(e+1,e+m+1,[](edge x,edge y){return x.w>y.w;});
	for(int i=1;i<=m;i++){
		auto [u,v,w]=e[i];
		if(ok[u])u=n+1;if(ok[v])v=n+1;
		u=find(u);v=find(v);
		if(u^v)fa[u]=v;else ans+=e[i].w;
	}printf("%lld\n",ans);
}