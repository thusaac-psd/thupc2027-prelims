#include<bits/stdc++.h>
#define ll long long
#define mxn 300003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define ld long double
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline int read(){
	int x=0;bool flag=true;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')flag=false;ch=getchar();}
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return flag?x:-x;
}
struct node{
	int x,y,z;
}a[mxn],c[mxn];
int n,m,s,t,fa[mxn];
vector<int>g[mxn],e[mxn];
bool b[mxn],v1[mxn],v2[mxn];
ll ans;
void dfs(int x){
	v1[x]=1;
	for(int i:g[x])if(!v1[i])dfs(i);
}
void dfs1(int x){
	v2[x]=1;
	for(int i:e[x])if(!v2[i])dfs1(i);
}
inline int get(int x){
	return fa[x]==x?x:fa[x]=get(fa[x]);
}
signed main(){
	n=read(),m=read();
	for(int i=1,x,y,z;i<=m;++i){
		x=read(),y=read(),z=read();
		g[x].pb(y),e[y].pb(x);
		a[i]={x,y,z};
	}
	s=read();
	for(int t=read();t;--t)b[read()]=1;
	dfs(s);
	rep(i,1,n)if(b[i]&&!v2[i])dfs1(i);
	rep(i,1,m){
		auto [x,y,z]=a[i];
		if(v1[x]&&v2[y])c[++t]={x,y,z},ans+=z;
	}
	sort(c+1,c+t+1,[](node x,node y){
		return x.z>y.z;
	});
	iota(fa+1,fa+n+1,1);
	int p=0;
	rep(i,1,n)if(b[i]){
		if(!p)p=i;
		else fa[get(i)]=get(p);
	}
	rep(i,1,t){
		auto [x,y,z]=c[i];
		// cout<<x<<' '<<y<<' '<<z<<endl;
		x=get(x),y=get(y);
		if(x==y)continue;
		fa[x]=y,ans-=z;
	}
	cout<<ans;
	return 0;
}