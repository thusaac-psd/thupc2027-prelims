#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(x,y,z) for(int x=y;x<=z;x++)
#define per(x,y,z) for(int x=y;x>=z;x--)
#define pii pair<int,int>
#define fir first
#define sec second
const int N=2e6+7;
int T,n;
inline int read(){
	int w=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9') w=w*10+c-'0',c=getchar();
	return w*f;
}
inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x<10) putchar(x+'0');
	else write(x/10),putchar(x%10+'0');
}
int a[N],sum[N];
vector<pii> e[N];
int fa[N][21],dep[N];
int g[N];
void dfs(int u,int f){
	fa[u][0]=f;
	dep[u]=dep[f]+1;
	for(auto tmp:e[u]){
		int v=tmp.fir,w=tmp.sec;
		if(v==f) continue;
		sum[v]=sum[u]+w;
		dfs(v,u);
	}
}
void dfs2(int u,int f){
	g[u]=abs(a[u])+sum[u];
	for(auto tmp:e[u]){
		int v=tmp.fir,w=tmp.sec;
		if(v==f) continue;
		dfs2(v,u);
		g[u]=max(g[u],g[v]);
	}
}
inline int LCA(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int k=20;k>=0;k--){
		if(dep[fa[u][k]]>=dep[v]) u=fa[u][k];
	}
	if(u==v) return u;
	per(k,20,0){
		if(fa[u][k]!=fa[v][k]) u=fa[u][k],v=fa[v][k];
	}
	return fa[u][0];
}
inline int dis(int u,int v){
	return sum[u]+sum[v]-2*sum[LCA(u,v)];
}
/*
1
3
2 -1 2
1 2
2 3
*/
void solve(){
	n=read();
	rep(i,1,n) e[i].clear();
	rep(i,1,n) a[i]=read(),g[i]=0;
	rep(i,1,n-1){
		int u=read(),v=read();
		e[v].push_back({u,abs(a[u]-a[v])});
		e[u].push_back({v,abs(a[u]-a[v])});
	}
	dfs(1,0);
	rep(k,1,20){
		rep(u,1,n) fa[u][k]=fa[fa[u][k-1]][k-1];
	}
//	cout<<dis(1,3)<<"\n";
	int ans=0;
	dfs2(1,0);
//	rep(i,1,n) cout<<a[i]<<" ";
//	cout<<"\n";
	rep(i,1,n) ans=max(ans,abs(a[i])*2);
	rep(rt,1,n){
		vector<int> vec;
		for(auto tmp:e[rt]){
			int v=tmp.fir,w=tmp.sec;
			if(v==fa[rt][0]) continue;
			vec.push_back(g[v]);
		}
		sort(vec.begin(),vec.end());
		reverse(vec.begin(),vec.end());
		for(auto val:vec){
			ans=max(ans,abs(a[rt])-sum[rt]+val);
		}
		if(vec.size()>=2){
			ans=max(ans,-2*sum[rt]+vec[0]+vec[1]);
		}
	}
	cout<<ans/2<<"\n";
}
signed main()
{
	T=read();
	while(T--){
		solve();
	}
	return 0;
}