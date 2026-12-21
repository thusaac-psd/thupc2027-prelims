#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define gt getchar
#define pt putchar
#define fst first
#define scd second
#define SZ(s) ((int)s.size())
#define all(s) s.begin(),s.end()
#define pb push_back
#define eb emplace_back
typedef long long ll;
typedef double db;
typedef long double ld;
typedef unsigned long long ull;
typedef unsigned int uint;
const int N=2005;
const int mod=1e9+7;
using namespace std;
using namespace __gnu_pbds;
typedef pair<int,int> pii;
template<class T,class I> inline bool chkmax(T &a,I b){return b>a?a=b,1:0;}
template<class T,class I> inline bool chkmin(T &a,I b){return b<a?a=b,1:0;}
inline bool __(char ch){return ch>=48&&ch<=57;}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;static char ch=gt();
	while(!__(ch)&&ch!=EOF) sgn|=(ch=='-'),ch=gt();
	while(__(ch)) x=(x<<1)+(x<<3)+(ch&15),ch=gt();
	if(sgn) x=-x;
}
template<class T,class ...I> inline void read(T &x,I &...x1){
	read(x);
	read(x1...);
}
template<class T> inline void print(T x){
	static char stk[70];short top=0;
	if(x<0) pt('-');
	do{stk[++top]=x>=0?(x%10+48):(-(x%10)+48),x/=10;}while(x);
	while(top) pt(stk[top--]);
}
template<class T> inline void printsp(T x){
	print(x);
	putchar(' ');
}
template<class T> inline void println(T x){
	print(x);
	putchar('\n');
}
int T,n,k,a[N],d[N][N],f[N][N],g[N][N],anc[N],stk[N],top,b[N];
bool vis[N];
vector<int> ed[N],pos[N];
vector<pii> vc[N];
void dfs(int u,int fa,int rt){
	stk[++top]=u,anc[u]=0;
	if(k<=0&&top+k/2>0) anc[u]=stk[top+k/2];
	for(int v:ed[u]){
		if(v==fa) continue;
		d[rt][v]=d[rt][u]+1,dfs(v,u,rt);
	}
	top--;
}
inline void add(int &a,int b){
	a+=b;
	if(a>=mod) a-=mod;
}
inline void del(int &a,int b){
	a-=b;
	if(a<0) a+=mod;
}
int dfn_L[N],dfn_R[N],ti,seq[N],fa[N],col[N];
void rdfs(int u){
	seq[dfn_L[u]=++ti]=u;
	for(int v:ed[u]) ed[v].erase(find(all(ed[v]),u)),rdfs(v);
	dfn_R[u]=ti;
}
void work(int u,int R){
	col[u]=R;
	for(int v:ed[u]) work(v,R);
}
int siz[N],inv[N],ban[N];
inline void solve(){
	read(n,k);
	for(int i=1;i<=n;++i) vector<int>().swap(ed[i]),vector<pii>().swap(vc[i]);
	inv[1]=1;
	for(int i=2;i<=n+1;++i) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	for(int u,v,i=1;i<n;++i){
		read(u,v);
		ed[u].eb(v),ed[v].eb(u);
	}
	map<int,int> mp;
	int tot=0;
	for(int i=1;i<=n;++i){
		read(a[i]);
		if(!mp[a[i]]) mp[a[i]]=++tot;
		b[i]=mp[a[i]];
	}
	for(int i=1;i<=n;++i){
		dfs(i,0,i);
		for(int j=1;j<=n;++j) if(a[i]!=a[j]&&a[j]-a[i]==d[i][j]+k&&anc[j]) vc[anc[j]].eb(i,j);
	}
	int ans=n;
	if(k>0||k%2){
		for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(abs(a[i]-a[j])==d[i][j]+k) ans++;
		return println(ans);
	}
	ti=0;
	rdfs(1);
	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) f[i][j]=g[i][j]=0;
	for(int _=n;_;--_){
		int u=seq[_];
		for(int i=1;i<=n;++i) col[i]=vis[i]=0,vector<int>().swap(pos[i]);
		col[u]=u;
		for(int v:ed[u]){
			work(v,v);
			for(int i=1;i<=n;++i){
				add(f[u][i],f[v][i]);
				del(g[v][i],f[v][i]);
			}
		}	
		for(int v:ed[u]) for(int i=1;i<=n;++i) add(g[v][i],f[u][i]);
		for(int v=1;v<=n;++v) if(d[u][v]==-k/2) pos[b[v]].eb(v);
		for(int i=1;i<=tot;++i){
			int all=SZ(pos[i]);
			if(!all) continue;
			ban[0]=0;
			for(int j:pos[i]){
				siz[col[j]]++;
				if(col[j]) ban[0]=j;
			}
			int prod=1;
			for(int v:{0,u}) prod=1ll*prod*(siz[v]+1)%mod,del(ans,siz[v]);
			for(int v:ed[u]) prod=1ll*prod*(siz[v]+1)%mod,del(ans,siz[v]);
			add(ans,prod-1);
			if(ban[0]) add(f[u][ban[0]],(1ll*prod*inv[siz[0]+1]-1)%mod);
			for(int v:ed[u]){
				ban[v]=0;
				for(int j:pos[i]) if(col[j]!=v){ban[v]=j;break;}
				if(ban[v]) add(g[v][ban[v]],(1ll*prod*inv[siz[v]+1]-1)%mod);
			}
			for(int j:pos[i]) siz[col[j]]--;
		}
		vector<int> V;
		for(int i=1;i<=n;++i) vector<int>().swap(pos[i]);
		for(auto [i,j]:vc[u]){
			if(!vis[i]) vis[i]=1,V.eb(i);
			pos[i].eb(j);
		}
		for(int i:V){
			int v=col[i],all=SZ(pos[i]);
			if(!v) continue;
			ban[0]=0;
			for(int j:pos[i]){
				siz[col[j]]++;
				if(col[j]) ban[0]=j;
			}
			int prod=1;
			for(int v:{0,u}) prod=1ll*prod*(siz[v]+1)%mod;
			for(int v:ed[u]) prod=1ll*prod*(siz[v]+1)%mod;
			add(ans,1ll*f[v][i]*(1ll*prod*inv[siz[v]+1]%mod-1)%mod);
			if(ban[0]) add(f[u][ban[0]],1ll*f[v][i]*(1ll*prod*inv[siz[v]+1]%mod*inv[siz[0]+1]%mod-1)%mod);
			vector<int> P;
			for(int j:pos[i]) if(col[j]!=v) P.eb(j);
			for(int z:ed[u]){
				if(z==v) continue;
				ban[z]=0;
				for(int j:P) if(col[j]!=z){ban[z]=j;break;}
			}
			for(int z:ed[u]) if(z!=v&&ban[z]) add(g[z][ban[z]],1ll*f[v][i]*(1ll*prod*inv[siz[v]+1]%mod*inv[siz[z]+1]%mod-1)%mod);
			for(int j:pos[i]) siz[col[j]]--;
		}
	}
	for(int _=1;_<=n;++_){
		int u=seq[_];
		for(int i=1;i<=n;++i) col[i]=vis[i]=0,vector<int>().swap(pos[i]);
		col[u]=u;
		for(int v:ed[u]){
			work(v,v);
			for(int i=1;i<=n;++i) add(g[v][i],g[u][i]);
		}	
		vector<int> V;
		for(auto [i,j]:vc[u]){
			if(!vis[i]) vis[i]=1,V.eb(i);
			pos[i].eb(j);
		}
		for(int i:V){
			int all=SZ(pos[i]);
			for(int j:pos[i]) siz[col[j]]++;
			int prod=1;
			for(int v:{0,u}) prod=1ll*prod*(siz[v]+1)%mod;
			for(int v:ed[u]) prod=1ll*prod*(siz[v]+1)%mod;
			add(ans,1ll*g[u][i]*(1ll*prod*inv[siz[0]+1]%mod-1)%mod);
			for(int v:ed[u]){
				ban[v]=0;
				for(int j:pos[i]) if(col[j]!=v){ban[v]=j;break;}
				if(ban[v]) add(g[v][ban[v]],1ll*g[u][i]*(1ll*prod*inv[siz[v]+1]%mod-1)%mod);
			}
			for(int j:pos[i]) siz[col[j]]--;
		}
	}
	println(ans);
}
signed main(){
	read(T);
	while(T--) solve();
	return 0;
}