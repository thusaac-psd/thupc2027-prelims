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
const int N=2e6+5;
int n;
ll f[N],g[N],h[N];
vector <int> adj[N];
long long a[N];
void dfs(int u,int fa){
	ll maxg=0,resg=0,minh=0,resh=0;
	for(auto v:adj[u]) if(v!=fa){
		dfs(v,u);
		f[u]+=f[v];
		if(g[v]>maxg) resg=maxg,maxg=g[v];
		else if(g[v]>resg) resg=g[v];
		if(h[v]<minh) resh=minh,minh=h[v];
		else if(h[v]<resh) resh=h[v];
	}
	a[u]=a[u]-resg-resh;
	g[u]=resg,h[u]=resh;
	f[u]+=max(0ll,maxg-resg-max(a[u],0ll)); 
	f[u]+=max(0ll,resh-minh+min(a[u],0ll));
	if(a[u]>0){
		g[u]=max(g[u],a[u]);
		
	}
	else{
		h[u]=min(h[u],a[u]);
		
	}
}
int main(){
	int T=read();
	while(T--){
		n=read();
		for(int i=1; i<=n; i++) a[i]=read();
		for(int i=1; i<n; i++){
			int u=read(),v=read();
			adj[u].push_back(v),adj[v].push_back(u);
		}
		dfs(1,0);
		printf("%lld\n",f[1]+g[1]-h[1]);
		for(int i=1; i<=n; i++){
			adj[i].clear();
			f[i]=g[i]=h[i]=0;
		}
	}
	
	return 0;
}
