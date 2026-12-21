#include<bits/stdc++.h>
using namespace std;
using namespace chrono;
#define int long long
#define rg register
#define PII pair<int,int>
void init();
//mt19937_64 rnd(steady_clock::now().time_since_epoch().count());
//int randint(int L,int R){
//	uniform_int_distribution<int>dist(L,R);
//	return dist(rnd);
//}
const int N=3e5+5;
struct node{
	int u,v,w;
};
int n,m,s,l,ans;
int p[N],q[N],fa[N];
bool vis[N],vis2[N];
node e[N];
vector<int>G[N],h[N];
bool cmp(node a,node b){
	return a.w>b.w;
}
int find(int x){
	while(fa[x]!=x)
		x=fa[x]=fa[fa[x]];
	return x;
}
void bfs(int st,int f,bool *b){
	int hd=0,tl=0;
	b[st]=1;
	q[++tl]=st;
	while(hd<tl){
		int x=q[++hd];
		if(!f){
			for(int i:G[x]){
				if(b[e[i].v])
					continue;
				b[e[i].v]=1;
				q[++tl]=e[i].v;
			}
		}else{
			for(int i:h[x]){
				if(b[e[i].u])
					continue;
				b[e[i].u]=1;
				q[++tl]=e[i].u;
			}
		}
	}
	return ;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>e[i].u>>e[i].v>>e[i].w;
		G[e[i].u].push_back(i);
		h[e[i].v].push_back(i);
	}
	cin>>s>>l;
	for(int i=1;i<=l;i++)
		cin>>p[i];
	for(int i=1;i<N;i++)
		fa[i]=i;
	bfs(s,0,vis);
	for(int i=1;i<=l;i++)
		if(!vis2[p[i]])
			bfs(p[i],1,vis2);
	for(int i=2;i<=l;i++)
		fa[find(p[i])]=find(p[1]);
	sort(e+1,e+m+1,cmp);
	for(int i=1;i<=m;i++){
		if(!vis[e[i].u]||!vis2[e[i].v])
			continue;
		int a=find(e[i].u),b=find(e[i].v);
		if(a==b)
			ans+=e[i].w;
		else
			fa[a]=b;
	}
	cout<<ans;
	return 0;
}
void init(){
	
	return ;
}