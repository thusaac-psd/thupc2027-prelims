#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=3e5+10;
int n,m;
struct edge{int u,v,w;}a[N],c[N];
bool operator <(edge a,edge b){return a.w<b.w;}
bool vis1[N],vis2[N];
vector<int> e[N];
int s,k,t[N];
queue<int> q;
int fa[N];
int find(int u){return u==fa[u]?u:fa[u]=find(fa[u]);}
signed main(){
//	freopen("1.in","r",stdin);
//	freopen("1.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++)cin>>a[i].u>>a[i].v>>a[i].w;
	cin>>s>>k;for(int i=1;i<=k;i++)cin>>t[i];
	for(int i=1;i<=m;i++)e[a[i].u].push_back(a[i].v);
	q.push(s);vis1[s]=true;
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int v:e[u])if(!vis1[v])vis1[v]=true,q.push(v);
	}
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<=m;i++)e[a[i].v].push_back(a[i].u);
	for(int i=1;i<=k;i++)q.push(t[i]),vis2[t[i]]=true;
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int v:e[u])if(!vis2[v])vis2[v]=true,q.push(v);
	}
	int idx=0;
	for(int i=1;i<=m;i++)if(vis1[a[i].u]&&vis2[a[i].v])c[++idx]=a[i];
	for(int i=0;i<=n;i++)fa[i]=i;
	for(int i=1;i<=k;i++)fa[t[i]]=0;
	sort(c+1,c+idx+1);
	ll ans=0;
	for(int i=idx;i>=1;i--){
		int u=find(c[i].u),v=find(c[i].v);
		if(find(u)==find(v))ans+=c[i].w;
		else{
			fa[find(u)]=find(v);
		}
	}
	cout<<ans<<endl;
}

