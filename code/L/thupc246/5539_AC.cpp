#include<bits/stdc++.h>
using namespace std;
int n,k;
vector<int> G[2001];
int a[2001],id[2001];
int dep[2001],cnt[2001];
long long f[2001];
long long fac[3001],ifac[3001];
constexpr long long mod=1e9+7;
long long qpow(long long x,long long y){
	auto res=1ll;
	while(y){
		if(y&1){
			res=res*x%mod;
		}
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int rt;
vector<int> sta;
void dfs0(int u,int fa){
	dep[u]=dep[fa]+1;
	sta.push_back(u);
	if(k>0 && !(k&1) && a[u]-a[rt]==dep[u]-k && (dep[u]>k || (dep[u]==k && u>rt))){
		++cnt[sta[dep[u]-k/2+1]];
	}
	for(auto &v:G[u]){
		if(v==fa)	continue;
		dfs0(v,u);
	}
	sta.pop_back();
}
void dfs1(int u,int fa){
	f[u]=0;
	long long x=(u!=rt && a[u]-a[rt]==dep[u]),y=0;
	for(auto &v:G[u]){
		if(v==fa)	continue;
		dfs1(v,u);
		(y+=f[v])%=mod;
	}
	f[u]=(x*y+x+y)%mod;
}
void dfs2(int u,int fa){
	long long x=1;
	for(auto &v:G[u]){
		if(v==fa)	continue;
		dfs2(v,u);
		(x*=(1+cnt[v]))%=mod;
	}
	f[u]=x-1;
	for(auto &v:G[u]){
		if(v==fa)	continue;
		(f[u]+=f[v]*x%mod*(fac[cnt[v]]*ifac[cnt[v]+1]%mod))%=mod;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	fac[0]=1;
	for(int i=1;i<=3000;i++){
		fac[i]=fac[i-1]*i%mod;
	}
	ifac[3000]=qpow(fac[3000],mod-2);
	for(int i=3000-1;i>=0;i--){
		ifac[i]=ifac[i+1]*(i+1)%mod;
	}
	int T;
	cin >> T;
	while(T--){
		cin >> n >> k;
		for(int i=1;i<=n;i++){
			G[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			cin >> a[i];
			id[i]=i;
		}
		long long ans=n;
		sort(id+1,id+n+1,[](int x,int y){return a[x]==a[y]?x<y:a[x]<a[y];});
		k=-k;
		for(int _=1;_<=n;_++){
			memset(cnt,0,sizeof(int)*(n+1));
			int i=id[_];
			rt=i;
			dep[0]=-1;
			dfs0(i,0);
			if(k<0 || (k&1)){
				for(int __=_+1;__<=n;__++){
					int j=id[__];
					if(a[j]-a[i]==dep[j]-k){
						++ans;
					}
				}
			} else if(k==0){
				dfs1(i,0);
				(ans+=f[i])%=mod;
			} else{
				dfs2(i,0);
				for(int j=1;j<=n;j++){
					if(dep[j]==k/2){
						(ans+=f[j])%=mod;
					}
				}
			}
		}
		if(ans<0)	ans+=mod;
		cout << ans << '\n';
	}
	return 0;
}
/*
dis[i]+dis[j]-2dis[z]+k=a[i]-a[j]
dis[i]+dis[j]-a[i]+a[j]=2dis[z]-k
(dis[i]-a[i])+(dis[j]+a[j])=2dis[z]-k
*/