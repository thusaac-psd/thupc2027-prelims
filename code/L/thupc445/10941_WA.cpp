#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N=2e3+5,H=1e9+7;
int n,k,T,tt,a[N],ans;
vector<int>G[N];
inline void init(){
	for(int i=1;i<=n;++i) G[i].clear();
}
namespace Sub1{
	int ans=0;
	vector<int>E[N];
	int p[N],vis[N],f[N],FF[N][N],g[N][N];
	inline void dfs(int x,int fa,int rt,int d,int df){
		if(x!=rt&&abs(a[x]-a[rt])==d) E[rt].pb(x);
		FF[rt][x]=df;
		for(auto v:G[x]) if(v!=fa) dfs(v,x,rt,d+1,(x==rt?v:df));
	}
	inline bool cmp(int x,int y){return a[x]<a[y];}
	inline void solve(){
		ans=0;
		for(int i=1;i<=n;++i) E[i].clear(),dfs(i,0,i,0,0),p[i]=i,vis[i]=f[i]=0;
		for(int i=1;i<=n;++i)
			for(int j=1;j<=n;++j) g[i][j]=0;
		sort(p+1,p+n+1,cmp);
		for(int i=1;i<=n;++i){
			int x=p[i];
			++f[x],vis[x]=1;
			for(auto v:E[x]) 
				if(!vis[v]){
					f[v]=(f[v]+f[x]-g[x][FF[x][v]]+H)%H;
					g[v][FF[v][x]]=(g[v][FF[v][x]]+f[x]-g[x][FF[x][v]]+H)%H;
				}
			ans=(ans+f[x])%H;
		}
		cout<<ans<<"\n";
	}
}
bitset<N>S[N];
inline void dfs(int x,int fa,int rt,int d){
	if(abs(a[x]-a[rt])==d+k) S[rt][x]=1,++ans;
	for(auto v:G[x]) if(v!=fa) dfs(v,x,rt,d+1);
}
inline void solve(){
	cin>>n>>k,init(),ans=0;
	for(int u,v,i=1;i<n;++i) cin>>u>>v,G[u].pb(v),G[v].pb(u);
	for(int i=1;i<=n;++i) cin>>a[i];
	if(k==0) return Sub1::solve();
	for(int i=1;i<=n;++i) S[i].reset(),dfs(i,0,i,0);
	ans/=2;
	int d1=0,d2=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)	if(S[i][j]) 
			for(int k=j+1;k<=n;++k) if(S[i][k]&&S[j][k]){
				++d1;
				d2+=(S[i]&S[j]&S[k]).count();
			}
	// cerr<<d1<<"\n";
	cout<<(ans+n+d1+d2/4)%H<<"\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	for(tt=1;tt<=T;++tt) solve();
}