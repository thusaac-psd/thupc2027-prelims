//#pragma GCC optimize("Ofast","unroll-loops","inline")
#include<bits/stdc++.h>
#define ll long long
//#define int ll
#define pb push_back
#define MP make_pair
#define pii pair<int,int>
#define fi first
#define se second
#define ull unsigned ll
using namespace std;
const int N=2e3+10,M=1e6+10,mod=1e9+7;
inline void Add(int &x,int y){x+=y;if(x>=mod) x-=mod;}
inline void Del(int &x,int y){x-=y;if(x<0) x+=mod;}
inline int add(int x,int y){x+=y;return x>=mod?x-mod:x;}
inline int del(int x,int y){x-=y;return x<0?x+mod:x;}
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=1ll*res*a%mod;
        a=1ll*a*a%mod;b>>=1;
    }
    return res;
}
vector<int> e[N];
int n,k,a[N];
namespace sub1{
	int d[N];
	map<int,int> mp[N];
	int f[N];
	void dfs(int u,int F,int o){
		d[u]=d[F]+1;
		f[u]=1;
		for(int v:e[u]) if(v!=F){
			dfs(v,u,o);
			if(mp[v].find(a[u]+o*d[u])!=mp[v].end())
				f[u]=1ll*f[u]*(mp[v][a[u]+o*d[u]]+1)%mod;
		}
		for(int v:e[u]) if(v!=F){
			if(mp[v].size()>mp[u].size()) mp[u].swap(mp[v]);
			for(pii x:mp[v]) if(x.se){
				if(mp[u].find(x.fi)==mp[u].end()) mp[u][x.fi]=x.se;
				else{
					int y=mp[u][x.fi]+1;
					mp[u][x.fi]=del(1ll*y*(x.se+1)%mod,1);
				}
			}
		}
		Add(mp[u][a[u]+o*d[u]],f[u]);
	}
	void DFS(int u,int F){
		d[u]=d[F]+1;
		f[u]=1;
		for(int v:e[u]) if(v!=F) DFS(v,u);
		for(int v:e[u]) if(v!=F){
			if(mp[v].size()>mp[u].size()) mp[u].swap(mp[v]);
			for(pii x:mp[v]) if(x.se){
				if(mp[u].find(x.fi)==mp[u].end()) mp[u][x.fi]=x.se;
				else Add(mp[u][x.fi],x.se);
			}
		}
		if(mp[u].find(a[u]+d[u])!=mp[u].end()) Add(f[u],mp[u][a[u]+d[u]]);
		Add(mp[u][a[u]+d[u]],f[u]);
	}
	void sv(){
		int ans=0;
		for(int u=1;u<=n;u++){
			for(int i=1;i<=n;i++) mp[i].clear(),f[i]=0;
			dfs(u,0,1);
			Add(ans,f[u]);
			for(int i=1;i<=n;i++) mp[i].clear(),f[i]=0;
			dfs(u,0,-1);
			Add(ans,f[u]);
		}
		for(int u=1;u<=n;u++){
			for(int i=1;i<=n;i++) mp[i].clear(),f[i]=0;
			DFS(u,0);
			Del(ans,f[u]);
		}
		cout<<ans<<'\n';
	}
}
namespace sub2{
	int d[N];
	int ans;
	void dfs(int u,int F,int A){
		if(F){
			if(abs(A-a[u])==d[u]+k) ++ans;
		}
		for(int v:e[u]) if(v!=F) d[v]=d[u]+1,dfs(v,u,A);
	}
	void sv(){
		ans=0;
		for(int i=1;i<=n;i++){
			d[i]=0;
			dfs(i,0,a[i]);
		}
		cout<<ans/2+n<<'\n';
	}
}
int inv[N];
namespace sub3{
	int d[N],r;
	bool vis[N],flag[N];
	int ans,fa[N];
	int st[N],tp;
	void predfs(int u,int F,int A){
		st[++tp]=u;
		if(F){
			if(abs(A-a[u])==d[u]+k) flag[u]=!vis[u];
			else flag[u]=0;
		}
		if(tp>=r&&r) fa[u]=st[tp-r+1];else fa[u]=0;
		if(!r) fa[u]=u;
		for(int v:e[u]) if(v!=F){
			d[v]=d[u]+1,predfs(v,u,A);
		}
		st[tp--]=0;
	}
	int f[N],g[N],h[N];
	void DP(int u,int F){
		int val=f[u];
		for(int v:e[u]) if(v!=F){
			val=1ll*val*(h[v]+1)%mod;
		}
		g[u]=del(val,f[u]);
		for(int v:e[u]) if(v!=F){
			f[v]=1ll*val*inv[h[v]+1]%mod;
			DP(v,u);
		}
	}
	void DP2(int u,int F){
		int val=1ll*f[u]*(1+flag[u])%mod;
		g[u]=del(val,f[u]);
		for(int v:e[u]) if(v!=F){
			f[v]=val;
			DP2(v,u);
		}
	}
	pii p[N];
	void sv(){
		ans=n;r=-k/2;
		for(int i=1;i<=n;i++) p[i]=MP(a[i],i),vis[i]=0,flag[i]=0;
		sort(p+1,p+n+1);
		for(int i=1;i<=n;i++){
			int u=p[i].se;
			d[u]=0;
			predfs(u,0,a[u]);
			for(int j=1;j<=n;j++) h[j]=f[j]=g[j]=0;
			flag[u]=0;
			for(int j=1;j<=n;j++) if(flag[j]&&fa[j]) h[fa[j]]++;
//			cerr<<u<<'\n';
//			for(int j=1;j<=n;j++) cerr<<h[j]<<" \n"[j==n];
			if(r){
				f[u]=1;DP(u,0);
				for(int j=1;j<=n;j++) Add(ans,g[j]);
			}
			else{
				f[u]=1;DP2(u,0);
				for(int j=1;j<=n;j++) Add(ans,g[j]);
			}
			vis[u]=1;
//			for(int j=1;j<=n;j++) cerr<<g[j]<<'\n';
//			cerr<<"!::"<<ans<<'\n';
		}
		cout<<ans<<'\n';
	}
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].pb(v),e[v].pb(u);
	for(int i=1;i<=n;i++) cin>>a[i];
//	if(k==0) sub1::sv();
	if(k>0||(k%2+2)%2==1) sub2::sv();
	else sub3::sv();
}
signed main(){
//	freopen("l.in","r",stdin);
//	freopen("l.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	for(int i=1;i<N;i++) inv[i]=qpow(i,mod-2);
	int T;cin>>T;
	while(T--) solve();
	return 0;
}
