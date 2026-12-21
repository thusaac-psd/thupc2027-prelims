#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define mk make_pair
#define lowbit(x) (x&(-x))
#define pb emplace_back
#define pr pair<int,int>
#define let const auto
#define all(A) A.begin(),A.end()
int read(){
	int x=0,f=1; char c=getchar();
	while(('0'>c||c>'9')&&c!='-') c=getchar();
	if(c=='-') f=0,c=getchar();
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return f?x:-x;
}
const int N=3e5+5;
int n,m;
vector <int> adj[N],radj[N];
int s,t[N],cnt;
int fr[N],to[N],val[N],bl[N];
bool vis1[N],vis2[N];
tuple <int,int,int> edge[N];
int tot;
int fa[N];
int find(int x){
	return x==fa[x]?x:fa[x]=find(fa[x]);
}
int main(){
	n=read(),m=read();
	for(int i=1; i<=m; i++){
		fr[i]=read(),to[i]=read(),val[i]=read();
		adj[fr[i]].push_back(to[i]),radj[to[i]].push_back(fr[i]);
	}
	s=read(),cnt=read();
	for(int i=1; i<=cnt; i++) t[i]=read(),bl[t[i]]=1;
	queue <int> q;
	q.push(s); vis1[s]=1;
	while(!q.empty()){
		int x=q.front(); q.pop();
		for(auto v:adj[x]) if(!vis1[v]){
			vis1[v]=1;
			q.push(v);
		}
	}
	for(int i=1; i<=cnt; i++) q.push(t[i]),vis2[t[i]]=1;
	while(!q.empty()){
		int x=q.front(); q.pop();
		for(auto v:radj[x]) if(!vis2[v]){
			vis2[v]=1;
			q.push(v);
		}
	}
	ll ans=0;
	for(int i=1; i<=m; i++) if(vis1[fr[i]]&&vis2[to[i]]){
		if(bl[fr[i]]) fr[i]=n+1;
		if(bl[to[i]]) to[i]=n+1;
		ans+=val[i];
		edge[++tot]=make_tuple(val[i],fr[i],to[i]);
	}
	sort(edge+1,edge+tot+1,greater <tuple <int,int,int> >());
	iota(fa+1,fa+n+2,1);
	for(int i=1; i<=tot; i++){
		auto [w,u,v]=edge[i];
		if(find(u)!=find(v)){
			fa[find(u)]=find(v);
			ans-=w;
		}
	}
	printf("%lld\n",ans);
	
	return 0;
}
