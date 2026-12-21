#include<bits/stdc++.h>
using ll=long long;
int n,k;
const int maxn=2e3+3,mod=1e9+7;
std::vector<int> G[maxn];
ll ans;
int dep[maxn];
int a[maxn],inv[maxn],x[maxn];
int cc,rk[maxn];
void dfs1(int u,int fa,int rt){
	if(u>rt and abs(a[u]-a[rt])==dep[u]+k){
		ans++;
	}
	for(int v:G[u]){
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs1(v,u,rt);
	}
}
void easy(){
	ans+=n;
	for(int i=1;i<=n;i++){
		dep[i]=0;
		dfs1(i,0,i);
	}
}
ll tot;
int sz[maxn],spe[maxn];
ll dp[maxn],dpspe[maxn];
ll INV(ll x){
	ll res=1;
	for(int i=mod-2;i;i>>=1,x=x*x%mod){
		res=res*x%mod;
	}
	return res;
}
void init(int u,int fa,int rt){
	int tmp=abs(a[u]-a[rt])-dep[u]-k;
	sz[u]=spe[u]=0;
	if(tmp==0 and (a[u]>a[rt])){
		sz[u]=1;
	}
	else if(tmp==0 and a[u]==a[rt] and u>rt){
		spe[u]=1;
	}
	dp[u]=dpspe[u]=1;
//	std::cout<<u<<"how"<<sz[u]<<" "<<fa<<"??\n";
	for(int v:G[u]){
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		init(v,u,rt);
		sz[u]+=sz[v];
//		std::cout<<"uv"<<u<<" "<<v<<" "<<sz[u]<<" "<<sz[v]<<"\n";
		spe[u]+=spe[v];
		dp[u]=dp[u]*(sz[v]+1)%mod;
		dpspe[u]=dpspe[u]*(spe[v]+1)%mod;
	}
//	std::cout<<u<<" "<<"?????"<<sz[u]<<" "<<dp[u]<<"\n";
}
int c[maxn][maxn];
void dfs4(int u,int fa,int rt){
	if(dep[u]==k/2){
		c[rt][rk[u]]++;
	}
	for(int v:G[u]){
		if(v==fa) continue;
		dfs4(v,u,rt);
	}
}
ll base;
int lian[maxn],cnt;
void dfs2(int u,int fa,int rt){
	lian[++cnt]=u;
	if(dep[u]<=k/2){
		
	}
	else if(dep[u]==k/2+1){
		base=dpspe[fa]*inv[(spe[u]+1)]%mod;
	}
	else if(dep[u]<=k+1){
		
	}
	else{
		int p=lian[cnt-(k/2)-1],q=lian[cnt-(k/2)];
		tot*=dp[p]*inv[sz[q]+1]%mod; tot%=mod;
	}
	if(abs(a[u]-a[rt])==dep[u]+k){
		if(dep[u]>k/2 and sz[u]>=2){
			ans+=base*tot%mod*(dp[u]-sz[u])%mod;
			ans%=mod;
			//std::cout<<base<<" "<<tot<<" "<<dp[u]-sz[u]<<"!!!\n";
		}
	}
	if(dep[u]>=k+1){
		ans+=(base*tot-1)%mod;
		ans%=mod;
	}
	for(int v:G[u]){
		if(v==fa) continue;
		dfs2(v,u,rt);
	}
	if(dep[u]>k+1){
		int p=lian[cnt-(k/2)-1],q=lian[cnt-(k/2)];
		tot*=INV(dp[p]*inv[sz[q]+1]%mod); tot%=mod;
	}
}
void solve(){
	std::cin>>n>>k;
	for(int i=1;i<=n;i++){
		G[i].clear();
	}
	ans=0;
	for(int i=1;i<n;i++){
		int u,v; std::cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		std::cin>>a[i];
		x[i]=a[i];
	}
	std::sort(x+1,x+1+n);
	cc=std::unique(x+1,x+1+n)-x-1;
	for(int i=1;i<=n;i++){
		rk[i]=std::lower_bound(x+1,x+1+cc,a[i])-x;
	}
	easy();
	if(k>0 or (k<0 and (k%2==1))) {
		std::cout<<ans<<"\n";
		return;
	}
	k=-k;
	std::cout<<ans<<"\n";
	for(int i=1;i<=n;i++){
		tot=base=1; dep[i]=0;
		init(i,0,i);
		dfs2(i,0,i);
		std::cout<<"pre"<<ans<<"\n";
		int sum[cc+1]={0};
		ll mul[cc+1]={0};
		for(int j=1;j<=cc;j++) mul[j]=1;
		for(int v:G[i]){
			for(int j=1;j<=cc;j++) {
				c[v][j]=0;
			}
			dfs4(v,i,v);
			for(int j=1;j<=cc;j++){
				std::cout<<v<<" "<<x[j]<<" "<<c[v][j]<<"???\n";
				std::cout<<"before"<<ans<<"\n";
				ans-=c[v][j];
				std::cout<<ans<<"deededeedeede\n";
				ans-=sum[j]*c[v][j];
				std::cout<<c[v][j]<<" "<<sum[j]<<"de\n";
				std::cout<<ans<<"dedede\n";
				ans%=mod;
				sum[j]+=c[v][j];
				mul[j]=mul[j]*(c[v][j]+1)%mod;
			}
			for(int j=1;j<=cc;j++){
				ans+=mul[j]-1;
				std::cout<<mul[j]<<"??\n";
			}
			ans%=mod;
		}
		ans%=mod;
		std::cout<<"now"<<ans<<"\n";
		std::cout<<i<<"debug\n";
		for(int j=1;j<=n;j++){
			std::cout<<sz[j]<<" "<<dp[j]<<" "<<spe[j]<<"\n";
		}
		std::cout<<"???\n";
	}
	std::cout<<ans<<" suasaushausuasgasyaa\n";
}
signed main(){
	inv[1]=1;
	for(int i=2;i<maxn;i++) inv[i]=-inv[mod%i]*(mod/i)%mod;
	int t; std::cin>>t; while(t--) solve();
}