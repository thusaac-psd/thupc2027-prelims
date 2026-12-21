#include<bits/stdc++.h>
#define int long long 
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
}
int T,n,ans,a[2000010],mn[2000010][2],mx[2000010][2];
vector<int> e[2000010];
void init(){
	ans=0;
	for(int i=1;i<=n;i++){
		mn[i][0]=mx[i][0]=0;
		mn[i][1]=mx[i][1]=0;
		e[i].clear();
	}
	return;
}
void dfs(int u,int fa){
	mn[u][1]=min(mn[u][1],a[u]);
	mx[u][1]=max(mx[u][1],a[u]);
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		for(int i=0;i<=1;i++){
			int x=mn[v][i],y=mx[v][i];
			if(a[u]<a[v]) x=min(x,x+a[u]-a[v]);
			else y=max(y,y+a[u]-a[v]);
			ans=max(ans,y-mn[u][i^1]);
			ans=max(ans,mx[u][i^1]-x);
		}
		for(int i=0;i<=1;i++){
			int x=mn[v][i],y=mx[v][i];
			if(a[u]<a[v]) x=min(x,x+a[u]-a[v]);
			else y=max(y,y+a[u]-a[v]);
			mn[u][i]=min(mn[u][i],x);
			mx[u][i]=max(mx[u][i],y);
		}
	}
	return;
}
void solve(){
	init();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	if(n==1){
		printf("%lld\n",abs(a[1]));
		return;
	} 
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	} 
	dfs(1,0);
	printf("%lld\n",ans);
	return;
} 
signed main(){
	int T=read();
	while(T--) solve();
	return 0;
}