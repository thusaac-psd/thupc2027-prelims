#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=(1<<20)+100;
int n,m,f[N],s,l,p[N],vis1[N],vis2[N];
struct sss{
	int u,v,w;
}a[N];
int find(int x){
	if(f[x]==x)return x;
	return f[x]=find(f[x]);
}
void merge(int x,int y){
	x=find(x);y=find(y);
	if(x!=y)f[x]=y;
}
vector<int>g[N],gg[N];
bool cmp(sss x,sss y){
	return x.w>y.w;
}
main(){
	cin>>n>>m;
	for(int i=1;i<=m;i++)cin>>a[i].u>>a[i].v>>a[i].w,g[a[i].u].push_back(a[i].v),gg[a[i].v].push_back(a[i].u);
	cin>>s>>l;
	for(int i=1,x;i<=l;i++)cin>>x,p[x]=1;
	queue<int>q;
	q.push(s);vis1[s]=1;while(!q.empty()){
		int u=q.front();q.pop();
		for(int v:g[u])if(!vis1[v]){
			vis1[v]=1;q.push(v);
		}
	}for(int i=1;i<=n;i++)if(p[i])q.push(i),vis2[i]=1;
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int v:gg[u])if(!vis2[v]){
			vis2[v]=1;q.push(v);
		}
	}
	int id=0;
	for(int i=1;i<=n;i++){
		f[i]=i;
		if(p[i]==1)id=i;
	}int ans=0;
	for(int i=1;i<=n;i++)if(p[i])merge(id,i);
	sort(a+1,a+m+1,cmp);
	for(int i=1;i<=m;i++){
		if(!vis1[a[i].u]||!vis2[a[i].v])continue;
		int x=find(a[i].u),y=find(a[i].v);
		if(x==y)ans+=a[i].w;else merge(x,y);
	}cout<<ans;
} 