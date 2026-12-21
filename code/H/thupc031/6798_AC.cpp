#include<bits/stdc++.h>
#define ll long long
#define mxn 2000003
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
int T,n,a[mxn];
vector<int>g[mxn];
ll f1[mxn],f2[mxn];
inline void upd(int x,ll y){
	if(y>=f1[x])f2[x]=f1[x],f1[x]=y;
	else if(y>f2[x])f2[x]=y;
}
void dfs(int x,int fa){
	f1[x]=f2[x]=max(0,a[x]);
	for(int i:g[x])if(i!=fa){
		dfs(i,x);
		upd(x,f1[i]+max(0,a[x]-a[i]));
		upd(x,f2[i]+min(0,a[x]-a[i]));
	}
}
void solve(){
	n=read();
	rep(i,1,n)a[i]=read();
	rep(i,1,n)g[i].clear();
	for(int i=1,x,y;i<n;++i){
		x=read(),y=read();
		g[x].pb(y),g[y].pb(x);
	}
	dfs(1,0);
	cout<<f1[1]+f2[1]-a[1]<<'\n';
}
signed main(){
	T=read();
	while(T--)solve();
	return 0;
}