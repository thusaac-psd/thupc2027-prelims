//#pragma GCC optimize(3)
#include<bits/stdc++.h>
using namespace std;
typedef double db;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define bcnt __builtin_popcount
const ll inf=1e17+7;
const int N=2005;
const int mod=1e9+7;
inline int inv(int x){
	int res=1;int y=mod-2;
	while(y){
		if(y&1) res=(1ll*res*x)%mod;
		x=(1ll*x*x)%mod,y>>=1; 
	}
	return res;
}
struct mint{
	int x=0;
	mint(){
		x=0;
	}
	mint(int y){
		x=y;
	}
	inline mint operator +(const mint &b) const{ 
		mint res;res.x=x+b.x-(x+b.x>=mod?mod:0);
		return res;
	}
	inline mint operator -(const mint &b) const{
		mint res;res.x=x-b.x+(x<b.x?mod:0);
		return res;
	}
	inline mint operator *(const mint &b) const{
		mint res;res.x=(1ll*x*b.x)%mod;
		return res;
	}
	inline mint operator /(const mint &b) const{
		mint res;res.x=(1ll*x*inv(b.x))%mod;
		return res;
	}
	inline mint &operator +=(const mint &b){ (x+=b.x)>=mod&&(x-=mod);return *this;}
	inline mint &operator -=(const mint &b){ (x-=b.x)<0&&(x+=mod);return *this;}
	inline mint &operator *=(const mint &b){ x=(1ll*x*b.x)%mod;return *this;}
	inline mint &operator /=(const mint &b){ x=(1ll*x*inv(b.x))%mod;return *this;}
	inline mint &operator =(const mint &b){ x=b.x;return *this;}
	inline mint operator +(const int &y) const{ 
		mint res;res.x=x+y-(x+y>=mod?mod:0);
		return res;
	}
	inline mint operator -(const int &y) const{
		mint res;res.x=x-y+(x<y?mod:0);
		return res;
	}
	inline mint operator *(const int &y) const{ 
		mint res;res.x=(1ll*x*y)%mod;
		return res;
	}
	inline mint operator /(const int &b) const{
		mint res;res.x=(1ll*x*inv(b))%mod;
		return res;
	}
	inline mint &operator +=(const int &y){ (x+=y)>=mod&&(x-=mod);return *this;}
	inline mint &operator -=(const int &y){ (x-=y)<0&&(x+=mod);return *this;}
	inline mint &operator *=(const int &y){ x=(1ll*x*y)%mod;return *this;}
	inline mint &operator /=(const int &b){ x=(1ll*x*inv(b))%mod;return *this;}
	inline mint &operator =(const int &y){ x=y;return *this;}
};
inline mint fp(mint x,int y){
	mint res=1;
	while(y){
		if(y&1) res*=x;
		x*=x,y>>=1;
	}
	return res;
}
int n,m,d,a[N],val[N],dep[N],dis[N][N],bj[N],s[N],id[N];
mint pw[N];
vector<int> g[N];
void dfs0(int rt,int u,int fa){
	dis[rt][u]=dis[rt][fa]+1;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs0(rt,v,u);
	}
}
void dfs(int rt,int u,int fa){
	bj[u]=(a[u]-a[rt]==dis[u][rt]),s[u]=s[fa]+bj[u];
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(rt,v,u);
	}
}
int b[N],c[N],lt[N],rt[N],add[N],del[N];
inline int mp(int x){
	int pos=lower_bound(b+1,b+n+1,x)-b;
	if(b[pos]!=x) return 0;
	return pos;
}
void dfs2(int rt,int u,int fa){
	int di=dis[rt][u];
	if(di==d) c[val[u]]++; 
	else if(di>d){
		int w=di-d;
		add[mp(a[u]+w)]++;
		del[mp(a[u]-w)]++;
	}
	for(int v:g[u]){
		if(v==fa) continue;
		dfs2(rt,v,u);
	}
}
mint dp[N][8],h[8];
void sol(){
	scanf("%d%d",&n,&m);
	int u,v;
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].pb(v),g[v].pb(u);
	}
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=n;i++) dis[i][0]=-1,dfs0(i,i,0);
	mint ans=n;
	pw[0]=1;
	for(int i=1;i<=n;i++) pw[i]=pw[i-1]*2;
	if(m>0){
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++){
			if(abs(a[i]-a[j])==m+dis[i][j]) ans+=1;
		}
	}else if(m==0){
		for(int i=1;i<=n;i++){
			dfs(i,i,0);
			for(int j=1;j<=n;j++){
				if(!bj[j]) continue;
				ans+=pw[s[j]-2];
			}
		}
	}else{
		if(m%2==0){
			for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++){
				if(abs(a[i]-a[j])==m+dis[i][j]){
					if(dis[i][j]+m!=0) ans-=1;
				}
			}
			for(int i=1;i<=n;i++) b[i]=a[i];
			sort(b+1,b+n+1);
			d=(-m)/2;
			for(int i=1;i<=n;i++){
				val[i]=lower_bound(b+1,b+n+1,a[i])-b;
				//printf("i:%d %d\n",i,val[i]);
			}
			for(int u=1;u<=n;u++){
				for(int i=1;i<=n;i++){
					for(int j=0;j<8;j++) dp[i][j]=0;
					dp[i][0]=1;
				}
				for(int v:g[u]){
					for(int j=1;j<=n;j++) c[j]=0,add[j]=del[j]=0;
					dfs2(u,v,u);
					for(int i=1;i<=n;i++){
						if(!c[i]&&!add[i]&&!del[i]) continue;
						ans-=c[i];
						for(int j=0;j<8;j++) h[j]=dp[i][j];
						if(c[i]){
							for(int j=0;j<8;j++) dp[i][j|1]+=h[j]*c[i];
						}
						if(add[i]){
							for(int j=0;j<8;j++){
								if(j&2) continue;
								dp[i][j|2]+=h[j]*add[i];
							}
						}
						if(del[i]){
							for(int j=0;j<8;j++){
								if(j&4) continue;
								dp[i][j|4]+=h[j]*del[i];
							}
						}
					}
				}
				for(int i=1;i<=n;i++){
					for(int j=1;j<8;j+=2) ans+=dp[i][j];
				}
			}
		}else{
			for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++){
				if(abs(a[i]-a[j])==m+dis[i][j]) ans+=1;
			}
		}
	}
	printf("%d\n",ans.x);
	for(int i=1;i<=n;i++) g[i].clear();
}
int main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	int T=1;
	scanf("%d",&T);
	while(T--) sol();
	return 0;
}

