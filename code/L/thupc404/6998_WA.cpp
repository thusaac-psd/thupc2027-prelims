#include<iostream>
#include<cstdio>
const long long mod = 1e9+7;
using namespace std;
int t,n,cnt,head[2020];
struct node{
	int v,prep;
}edge[4040];
void add(int u,int v){
	edge[++cnt] = (node){v,head[u]};
	head[u] = cnt;
}int dep[2020],siz[2020],tot,dfn[2020],id[2020];
long long dp[2020][2],sum[2020202],ans,a[2020],k;
int ct,son[2020202][2];
void pushup(int u){sum[u] = (sum[son[u][0]]+sum[son[u][1]])%mod;}
void change(int u,long long l,long long r,long long i,long long x){
	if(!u||l>r||i<l||i>r) return;
	if(l==r){
		(sum[u] += x)%=mod;
		return;
	}long long mid = (l+r)>>1;
	if(i<=mid){
		if(!son[u][0]) son[u][0] = ++ct,son[ct][0] = son[ct][1] = sum[ct] = 0;
		change(son[u][0],l,mid,i,x);
	}else{
		if(!son[u][1]) son[u][1] = ++ct,son[ct][0] = son[ct][1] = sum[ct] = 0;
		change(son[u][1],mid+1,r,i,x);
	}pushup(u);
}long long check(int u,long long l,long long r,long long i){
	if(!u||l>r||i<l||i>r) return 0;
	if(l==r) return sum[u];
	long long mid = (l+r)>>1;
	if(i<=mid) return check(son[u][0],l,mid,i);
	else return check(son[u][1],mid+1,r,i);
}void dfs(int u,int fa){
	dep[u] = dep[fa]+1,siz[u] = 1,id[dfn[u]=++tot] = u,dp[u][0] = dp[u][1] = 1;
	for(int i = head[u];i;i = edge[i].prep){
		int v = edge[i].v;
		if(v==fa) continue;
		dfs(v,u);
		for(int j = dfn[u]+siz[u];j<=dfn[u]+siz[v]+siz[u]-1;j++){
			int p = id[j];
			ans += check(1,-4e9,4e9,a[p]+dep[p]-2*dep[u]+k)*dp[p][0]%mod;
			ans += check(2,-4e9,4e9,a[p]-dep[p]+2*dep[u]-k)*dp[p][1]%mod;
			if(a[p]>=a[u]&&a[p]-a[u]==dep[p]-dep[u]+k) ans += dp[u][0]*dp[p][1]%mod;
			if(a[p]<=a[u]&&a[u]-a[p]==dep[p]-dep[u]+k) ans += dp[u][1]*dp[p][0]%mod;
		}for(int j = dfn[u]+siz[u];j<=dfn[u]+siz[v]+siz[u]-1;j++){
			int p = id[j];
			change(1,-4e9,4e9,a[p]-dep[p],dp[p][1]);change(1,-4e9,4e9,a[p]+dep[p],dp[p][0]);
			if(a[p]>=a[u]&&a[p]-a[u]==dep[p]-dep[u]+k) dp[u][1] += dp[p][1];
			if(a[p]<=a[u]&&a[u]-a[p]==dep[p]-dep[u]+k) dp[u][0] += dp[p][0];
		}siz[u] += siz[v];
		ans%=mod,dp[u][0]%=mod,dp[u][1]%=mod;
	}ct = 2,son[1][0] = son[1][1] = son[2][0] = son[2][1] = sum[1] = sum[2] = 0;
}
int main(){
	scanf("%d",&t);
	while(t--){
		cnt = ans = tot = 0;for(int i = 1;i<=n;i++) head[i] = 0;
		ct = 2;son[1][0] = son[1][1] = son[2][0] = son[2][1] = sum[1] = sum[2] = 0;
		for(int i = 1;i<=n;i++) id[i] = dfn[i] = 0;
		scanf("%d%lld",&n,&k);
		for(int i = 1;i<n;i++){
			int u,v;scanf("%d%d",&u,&v);
			add(u,v);add(v,u);
		}for(int i = 1;i<=n;i++) scanf("%lld",&a[i]);
		dfs(1,0);printf("%lld\n",((ans+n)%mod+mod)%mod);
		//for(int i = 1;i<=n;i++) printf("%lld %lld\n",dp[i][0],dp[i][1]);
	}
	return 0;
}