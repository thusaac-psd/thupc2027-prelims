#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
int powdv(int x,int y=mod-2){
	int ans=1;
	while(y){
		if(y&1)ans=1ll*ans*x%mod;
		y>>=1,x=1ll*x*x%mod;
	}
	return ans;
}
const int N=2005;
int n,k,ny[N];
#define vi vector<int>
#define eb emplace_back
vi g[N];
int d[N][N];
void dfs1(int x,int la,int co){
	for(auto cu:g[x]){
		if(cu==la)continue;
		d[co][cu]=d[co][x]+1;dfs1(cu,x,co);
	}
}
int a[N],p,b[N],c[N];
int pl[N],pt,v1[N],v2[N],fa[N];
int bg[N],bt,gb[N],en[N];
vi g0[N];
void dfs2(int x,int la){
	pl[++pt]=x;bg[x]=en[x]=++bt;gb[bg[x]]=x;
	if(pt>=p)v1[x]=1,v2[x]=pl[pt-p+1];
	else v1[x]=0;
	g0[x].clear();
	for(auto cu:g[x]){
		if(cu==la)continue;
		fa[cu]=x;dfs2(cu,x);en[x]=en[cu];
		g0[x].eb(bg[cu]);
	}
	--pt;
}
int lz[4*N];
inline void put(int o,int z){
	lz[o]=z;
}
inline void pud(int o){
	if(lz[o])put(o<<1,lz[o]),put(o<<1|1,lz[o]),lz[o]=0;
}
void add(int l,int r,int o,int ll,int rr,int z){
	if(l>=ll&&r<=rr){
		put(o,z);return;
	}
	pud(o);
	int mid=(l+r)>>1;
	if(mid>=ll)add(l,mid,o<<1,ll,rr,z);
	if(mid<rr)add(mid+1,r,o<<1|1,ll,rr,z);
}
int query(int l,int r,int o,int x){
	if(lz[o])return lz[o];
	int mid=(l+r)>>1;
	if(x<=mid)return query(l,mid,o<<1,x);
	return query(mid+1,r,o<<1|1,x);
}
vi gc[N];
int cnt[N],pd[N];
//cnt:p-1次祖先的个数
//pd:p-1次祖先节点集合
#define pii pair<int,int>
pii ip[N];
int f1[N],f[N];
int solve(int rt,int m){
	if(!m||ip[1].first!=rt)return 0;
	int ans=0;
	for(int i=1;i<=m;++i){
		int x=ip[i].first,y=ip[i].second;
		f1[x]=y;f[x]=1;
		if(i!=1){
			int fx=query(1,n,1,bg[x]);
			f[x]=f[fx];
			int w=upper_bound(g0[fx].begin(),g0[fx].end(),bg[x])-g0[fx].begin()-1;
			int ez=gb[g0[fx][w]];
			f[x]=1ll*f[x]*ny[cnt[ez]+1]%mod;
			if(fx==rt)f[x]-=1;
		}
		add(1,n,1,bg[x],en[x],x);
		ans=(ans+1ll*(f1[x]-1)*f[x])%mod;
		f[x]=1ll*f[x]*f1[x]%mod;
	}
	return ans;
}
int ah,cn[N],r0;
void dfs3(int x,int la){
	int cc=++cn[c[x]];
	if(cc>=3&&c[x]==c[r0]){
		ah=(ah+powdv(2,cc-2)-1)%mod;
	}
	for(auto cu:g[x]){
		if(cu==la)continue;
		dfs3(cu,x);
	}
	--cn[c[x]];
}
int pb[N],ma1[N],ma2[N],wz[N],mat=0;
int main(){
	int T;scanf("%d",&T);
	while(T--){
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;++i)g[i].clear();
		for(int i=1;i<=n+1;++i)ny[i]=powdv(i);
		for(int i=1;i<n;++i){
			int u,v;scanf("%d%d",&u,&v);
			g[u].eb(v);g[v].eb(u);
		}
		for(int i=1;i<=n;++i){
			d[i][i]=0;dfs1(i,0,i);
		}
		for(int i=1;i<=n;++i)scanf("%d",&a[i]);
		int ans=n;
		for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
			if(abs(a[i]-a[j])==d[i][j]+k)++ans;
		}
		if(k<0&&k%2==0){
			p=(-k/2);
			for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
				if(d[i][j]==abs(a[i]-a[j])+2*p)--ans;
			}
			for(int r=1;r<=n;++r){
				if(p>=n)continue;
				pt=0;fa[r]=0;bt=0;dfs2(r,0);
				for(int i=1;i<=n;++i){
					b[i]=a[i]-d[r][i];pb[i]=i;
				}
				sort(pb+1,pb+n+1,[&](int x,int y){
					return b[x]<b[y];
				});
				int ct=0;
				for(int i=1;i<=n;){
					int j=i;
					while(j<=n&&b[pb[j]]==b[pb[i]])++j;
					gc[++ct].resize(j-i);
					for(int k=i;k<j;++k)gc[ct][k-i]=pb[k],c[pb[k]]=ct;
					i=j;
				}
				vector<int>d1(n+1);
				for(int t=1;t<=ct;++t){
					int tt=0;
					for(auto i:gc[t])if(v1[i]){
						++cnt[v2[i]];
						if(d1[v2[i]]!=t){
							d1[v2[i]]=t;
							pd[++tt]=v2[i];
						}
					}
					++mat;int pit=0;
					for(int i=1;i<=tt;++i){
						int x=pd[i];
						if(fa[x]){
							int f=fa[x];
							if(f==r)ans=(ans+mod-cnt[x])%mod;
							if(ma1[f]!=mat){
								ma1[f]=mat,ma2[f]=cnt[x]+1;
								wz[++pit]=f;
							}else ma2[f]=1ll*ma2[f]*(cnt[x]+1)%mod;
						}
					}
					for(int i=1;i<=pit;++i)ip[i]=make_pair(wz[i],ma2[wz[i]]);
					sort(ip+1,ip+pit+1,[&](auto x,auto y){
						return bg[x.first]<bg[y.first];
					});
					ans=(ans+solve(r,pit))%mod;
					for(auto i:gc[t])if(v1[i])--cnt[v2[i]];
				}
			}
		}else if(k==0){
			for(int r=1;r<=n;++r){
				int ct=0;
				for(int i=1;i<=n;++i){
					b[i]=a[i]-d[r][i];pb[i]=i;
				}
				sort(pb+1,pb+n+1,[&](int x,int y){
					return b[x]<b[y];
				});
				for(int i=1;i<=n;){
					int j=i;
					while(j<=n&&b[pb[j]]==b[pb[i]])++j;
					gc[++ct].resize(j-i);
					for(int k=i;k<j;++k)gc[ct][k-i]=pb[k],c[pb[k]]=ct;
					i=j;
				}
				ah=0;
				r0=r;dfs3(r,0);
				ans=(ans+ah)%mod;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}