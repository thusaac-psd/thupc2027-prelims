#include<bits/stdc++.h>
#include<cassert>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod 1000000007
#define maxn 2005
#define int long long
#define pb push_back
#define popc __builtin_popcountll
#define pii std::pair<int,int>
#define arr(x) std::array<int,x>
#define fi first
#define se second
bool Mst;
int T,n,K,D,a[maxn];
std::vector<int> to[maxn];
int ans,dis[maxn];
void dfs(int x,int fa,int d){
	dis[x]=d;
	for(int v:to[x]) if(v!=fa){
		dfs(v,x,d+1);
	}
}
void prts1(){
	for(int i=1;i<=n;i++){
		dfs(i,0,0);
		for(int j=i+1;j<=n;j++){
			if(std::llabs(a[i]-a[j])==dis[j]+K){
				ans++;
			}
		}
	}
}
int dfn[maxn],siz[maxn],f[maxn],clk;
std::queue<int> que[maxn];
int calc(int x,int d){ // sub_x dep=d
	if(d>n||d<0) return 0;
	int ret=0;
	while(!que[d].empty()&&que[d].front()<dfn[x]) que[d].pop();
	while(!que[d].empty()&&que[d].front()<dfn[x]+siz[x]){
		// assert(que[d].front()>=dfn[x]);
		que[d].pop();
		ret++;
	}
	return ret;
}
int g[maxn];
void dfs1(int x,int fa,int d,int rt){
	dfn[x]=++clk,siz[x]=1;
	int all=1,f1=0;
	// >=2 =d or 1 >d, >=1 =d
	std::vector<int> pre,suf,ch;
	for(int v:to[x]) if(v!=fa){
		dfs1(v,x,d+1,rt),siz[x]+=siz[v];
		(f[x]+=f[v])%=mod,(g[x]+=g[v])%=mod;
		ch.pb(v);
		int t=calc(v,d+D);
		// printf("rt = %lld %lld -> %lld t=%lld\n",rt,x,v,t);
		(all*=t+1)%=mod,(f1+=t)%=mod;
		(g[x]+=t)%=mod;
		pre.pb(t+1),suf.pb(t+1);
	}
	(f[x]+=mod+all-f1-1)%=mod;
	int sz=pre.size();
	for(int i=1;i<sz;i++){
		(pre[i]*=pre[i-1])%=mod;
	}
	for(int i=sz-2;i>=0;i--){
		(suf[i]*=suf[i+1])%=mod;
	}
	for(int i=0;i<sz;i++){
		int l=i==0?1:pre[i-1],r=i==sz-1?1:suf[i+1];
		(f[x]+=(l*r%mod+mod-1)*(f[ch[i]]+g[ch[i]])%mod)%=mod;
	}
	// printf("^ %lld %lld %lld %lld %lld\n",a[x],rt,x,a[x]-d,a[rt]+K);
	if((a[x]>a[rt]||(a[x]==a[rt]&&x>rt))&&a[x]-d==a[rt]+K){
		// puts("*");
		que[d].push(dfn[x]);
	}
}
void prts2(){
	// printf("! %lld\n",ans);
	for(int i=1;i<=n;i++){
		dfs1(i,0,0,i);
		(ans+=f[i])%=mod;
		clk=0;
		for(int j=0;j<=n;j++){
			dfn[j]=siz[j]=f[j]=g[j]=0;
			while(!que[j].empty()) que[j].pop();
		}
	}
}
void dfs2(int x,int fa,int d,int rt){
	for(int v:to[x]) if(v!=fa){
		dfs2(v,x,d+1,rt);
		(f[x]+=f[v])%=mod;
	}
	if((a[x]>a[rt]||(a[x]==a[rt]&&x>rt))&&a[x]-d==a[rt]){
		f[x]=(2*f[x]+1)%mod;
	}
}
void prts3(){
	ans=0;
	for(int i=1;i<=n;i++){
		dfs2(i,0,0,i);
		(ans+=f[i]+1)%=mod;
		// printf("%lld\n",ans);
		for(int j=1;j<=n;j++){
			f[j]=0;
		}
	}
}
void prts(){
	scanf("%lld%lld",&n,&K);
	for(int i=1,u,v;i<n;i++){
		scanf("%lld%lld",&u,&v);
		to[u].pb(v),to[v].pb(u);
	}
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
	}
	ans=n;
	prts1();
	if(K==0) prts3();
	else if(K<0&&(K%2+2)%2==0) D=-K/2,prts2();
	printf("%lld\n",ans);
}
void clr(){
	for(int i=1;i<=n;i++){
		to[i].clear();
	}
}
bool Med;
signed main(){
	fprintf(stderr,"used: %lld MB\n" ,(&Med-&Mst)/1024/1024);
	scanf("%lld",&T);
	while(T--) prts(),clr();	
	return 0;
}
