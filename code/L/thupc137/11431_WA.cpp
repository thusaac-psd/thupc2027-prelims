#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pb emplace_back
const int M=2e3+5,mod=1e9+7;
using pii=pair<int,int>;
int n,k,rt,ans;
int a[M],pw[M],dep[M],num[M];
vector<int>g[M];
inline void dfs1(int x,int fa){
	for(int y:g[x]) if(y!=fa)
		dep[y]=dep[x]+1,dfs1(y,x);
	if(abs(a[rt]-a[x])==dep[x]+k) ++ans;
}
inline void dfs2(int x,int fa){
	for(int y:g[x]) if(y!=fa)
		dep[y]=dep[x]+1,dfs2(y,x);
	if(dep[x]*-2==k) ++num[x];
}
inline void dfs3(int x,int fa,int d,int cnt,int s){
	bool flag=0;
	if(abs(a[s]-a[x])==d&&a[s]<a[x]) flag=1;
	if(flag) ans=(ans+pw[cnt])%mod;
	for(auto y:g[x]) if(y!=fa)
		dfs3(y,x,d+1,cnt+flag,s);
}
inline int C(int x){return x*(x-1)*(x-2)*(x-3)/24%mod;}
namespace CBS { // 3 个
	int fa[2005],dep[2005],lc[2005][2005],dfn[2005],ed[2005],rk[2005],T;
	int ne[2005][2005];
	void dfs(int x) {
		dfn[x]=++T, rk[T]=x;
		for(auto y:g[x]) {
			if(y==fa[x]) continue;
			fa[y]=x, dep[y]=dep[x]+1, dfs(y);
		}
		ed[x]=T;
	}
	void setne(int x, int rt, int rtne) {
		ne[rt][x]=rtne;
		for(auto y:g[x]) {
			if(y==fa[x]) continue;
			setne(y,rt,rtne);
		}
	}
	void init() {
		for(int i=1; i<=n; i++) {
			fa[i]=0, dep[i]=0, dfs(i);
			for(auto j:g[i]) setne(j,i,j);
		}
		T=0, fa[1]=0, dep[1]=0, dfs(1);
		for(int ii=1; ii<=n; ii++) {
			int i=rk[ii];
			for(int jj=1; jj<=n; jj++) {
				int j=rk[jj];
				if(i==j) lc[i][j]=i;
				else if(dep[i]>dep[j]) lc[i][j]=lc[fa[i]][j];
				else lc[i][j]=lc[i][fa[j]];
			}
		}
	}
	int dis(int x, int y) {
		return dep[x]+dep[y]-2*dep[lc[x][y]];
	}
	int subt(int x, int y) {
		return dfn[y]<=dfn[x] && dfn[x]<=ed[y];
	}
	int f[2005][2005],f2[2005][2005],f3[2005][2005];
	// i 子树内 dis(i,x)==k/2
	// i 子树内 dis(fa[i],x)==k/2
	// i 反子树内 dis(i,x)==k/2
	int fs[2005][2005];
	pair<int,int> aa[2005];
	int b[2005];
	void ATRI() {
		init();
		for(int i=1; i<=n; i++) aa[i]={a[i],i};
		sort(aa+1,aa+1+n);
		for(int i=1; i<=n; i++) b[aa[i].second]=i;
		for(int i=1; i<=n; i++) {
			for(int j=1; j<=n; j++)
				if(subt(j,i) && -2*dis(i,j)==k)
					f[i][b[j]]++;
			if(i>1) {
				for(int j=1; j<=n; j++)
					if(subt(j,i) && -2*dis(fa[i],j)==k)
						f2[i][b[j]]++;
				for(int j=1; j<=n; j++)
					if(!subt(j,i) && -2*dis(i,j)==k)
						f3[i][b[j]]++;
			}
			for(int j=1; j<=n; j++) f[i][j]+=f[i][j-1];
			for(int j=1; j<=n; j++) f2[i][j]+=f2[i][j-1];
			for(int j=1; j<=n; j++) f3[i][j]+=f3[i][j-1];
		}
		for(int ii=2; ii<=n; ii++) {
			int i=rk[ii];
			for(int j=1; j<=n; j++) fs[i][j]=f[fa[i]][j]-f2[i][j]+fs[fa[i]][j];
		}
		for(int i=1; i<=n; i++) {
			for(int j=i+1; j<=n; j++) {
				if(b[i]<b[j] && a[j]-a[i]==dis(i,j)+k) {
					// (i,j) 是主链
					int cnt=0;
					if(lc[i][j]!=i && lc[i][j]!=j) {
						int n1=ne[lc[i][j]][i], n2=ne[lc[i][j]][j];
						cnt+=(fs[i][b[j]-1]-fs[i][b[i]])-(fs[n1][b[j]-1]-fs[n1][b[i]]);
						cnt+=(fs[j][b[j]-1]-fs[j][b[i]])-(fs[n2][b[j]-1]-fs[n2][b[i]]);
						cnt+=f[i][b[j]-1]-f[i][b[i]];
						cnt+=f[j][b[j]-1]-f[j][b[i]];
						cnt+=(f[lc[i][j]][b[j]-1]-f[lc[i][j]][b[i]])-(f2[n1][b[j]-1]-f2[n1][b[i]])-(f2[n2][b[j]-1]-f2[n2][b[i]]);
						cnt+=f3[lc[i][j]][b[j]-1]-f3[lc[i][j]][b[i]];
					} else {
						int rev=0;
						if(lc[i][j]==j) swap(i,j), rev=1;
						cnt+=(fs[j][b[j]-1]-fs[j][b[i]])-(fs[i][b[j]-1]-fs[i][b[i]]);
						cnt+=f[j][b[j]-1]-f[j][b[i]];
						cnt+=f3[i][b[j]-1]-f3[i][b[i]];
						if(rev) swap(i,j);
					}
					(ans+=cnt)%=mod;
				}
			}
		}
	}
}
inline void OIer_WiFi(){
	scanf("%lld%lld",&n,&k),ans=0;
	for(int i=1,u,v;i<n;++i){
		scanf("%lld%lld",&u,&v);
		g[u].pb(v),g[v].pb(u);
	}
	for(int i=1;i<=n;++i) scanf("%lld",a+i);
	if(!k){
		ans=n;
		for(int i=1;i<=n;++i) dfs3(i,0,0,0,i);
	} else {
		for(int i=1;i<=n;++i)
			rt=i,dep[i]=0,dfs1(i,0);
		ans>>=1,ans+=n;
		if(k<0&&(k%2==0)){
			CBS::ATRI();
			vector<int>pos;
			for(int i=1;i<=n;++i) pos.pb(a[i]);
			sort(pos.begin(),pos.end());
			for(int i=1;i<=n;++i)
				a[i]=lower_bound(pos.begin(),pos.end(),a[i])-pos.begin();
			for(int i=1;i<=n;++i){
				dfs2(i,0);
				for(int j=0;j<=n;++j) (ans+=C(num[j]))%=mod,num[j]=0;
			}
		}
	} printf("%lld\n",ans%mod);
	for(int i=1;i<=n;++i) g[i].clear();
}
signed main(){
	int T; scanf("%lld",&T);
	pw[0]=1;
	for(int i=1;i<M;++i) pw[i]=pw[i-1]*2%mod;
	while(T--) OIer_WiFi();
	return 0;
}