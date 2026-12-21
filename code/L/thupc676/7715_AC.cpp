#include <bits/stdc++.h>
//#define int long long
#define mid ((l+r)>>1)
#define lowbit(x) (x&(-x))
using namespace std;
const int mod=1e9+7;
inline void add(int &i,int j){
	i+=j;
	if(i>=mod) i-=mod;
}
inline void iv2(int &i){
	if(i&1) i=(i+mod)>>1;
	else i>>=1;
}
int qp(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=1ll*ans*a%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return ans;
}
vector<int> vc[2005];
int n,k,a[2005];
int dep[2005];
int rem[2005];
int lsh[2005],b[2005];
vector<int> oper[2005];
int pw[2005],ipw[2005],inv[2005];
void dfs0(int now,int fa){
	dep[now]=dep[fa]+1;
	for(auto v:vc[now]){
		if(v==fa) continue;
		dfs0(v,now);
	}
}
void dfs1(int now,int fa){
	dep[now]=dep[fa]+1;
	rem[dep[now]]=now;
	if(dep[now]>=(k>>1)) oper[rem[dep[now]-(k>>1)+1]].push_back(now);
	for(auto v:vc[now]){
		if(v==fa) continue;
		dfs1(v,now);
	}
}
int ans,req;
void dfs2(int now,int fa,int coef){
	if(a[now]-dep[now]==req){
		add(ans,coef);
		add(coef,coef);
	}
	for(auto v:vc[now]){
		if(v==fa) continue;
		dfs2(v,now,coef);
	}
}
int dp[2005],ucnt[2005],ncnt[2005];
void dfs3(int now,int fa){
	for(auto v:vc[now]) if(v!=fa) for(auto u:oper[v]) ncnt[b[u]]++;
	for(auto v:vc[now]) if(v!=fa) for(auto u:oper[v]) if(ncnt[b[u]]) add(ans,mod-dp[b[u]]),ncnt[b[u]]=0;
	for(auto v:vc[now]) if(v!=fa){
		for(auto u:oper[v]) ncnt[b[u]]++;
		for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=1ll*dp[b[u]]*(ncnt[b[u]]+1)%mod,ncnt[b[u]]=0;
	}
	for(auto v:vc[now]) if(v!=fa) for(auto u:oper[v]) ncnt[b[u]]++;
	for(auto v:vc[now]) if(v!=fa) for(auto u:oper[v]) if(ncnt[b[u]]) add(ans,dp[b[u]]),ncnt[b[u]]=0;
	for(auto v:vc[now]) if(v!=fa){
		for(auto u:oper[v]) ncnt[b[u]]++;
		for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=1ll*dp[b[u]]*inv[ncnt[b[u]]+1]%mod,ncnt[b[u]]=0;
		dfs3(v,now);
		for(auto u:oper[v]) ncnt[b[u]]++;
		for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=1ll*dp[b[u]]*(ncnt[b[u]]+1)%mod,ncnt[b[u]]=0;
	}
	for(auto v:vc[now]) if(v!=fa){
		for(auto u:oper[v]) ncnt[b[u]]++;
		for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=1ll*dp[b[u]]*inv[ncnt[b[u]]+1]%mod,ncnt[b[u]]=0;
	}
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) vc[i].clear();
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	for(int i=1;i<=n;i++) cin>>a[i];
	ans=0;
	if(k>0||((-k)&1)){
		for(int i=1;i<=n;i++){
			dfs0(i,0);
			for(int j=1;j<=n;j++){
				if(j==i) ans+=2;
				else if(llabs(a[i]-a[j])==dep[j]-1+k) ans++;
			}
		}
		cout<<(ans/2)%mod<<"\n";
		return ;
	}
	else if(k==0){
		for(int i=1;i<=n;i++){
			dfs0(i,0);
			req=a[i]-1;
			add(ans,1);
			for(auto v:vc[i]) dfs2(v,i,1); 
		}
		cout<<ans%mod<<"\n";
		return ;
	}
	else{
		k=-k;
		ans=n;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) oper[j].clear();
			dfs1(i,0);
//			cout<<i<<"\n";
//			for(int j=1;j<=n;j++){
//				cout<<j<<"  ";
//				for(auto v:oper[j]) cout<<v<<" "; cout<<"\n";
//			}
//			cout<<"\n";
			unordered_map<int,int> mp; int top=0;
			for(int j=1;j<=n;j++){
				int t=a[j]-dep[j];
				b[j]=mp[t];
				if(!b[j]) b[j]=mp[t]=++top;
//				cout<<b[j]<<" ";
			}
//			cout<<"\n";
//			for(int j=1;j<=n;j++) lsh[j]=a[j]-dep[j];
//			sort(lsh+1,lsh+n+1); int top=unique(lsh+1,lsh+n+1)-lsh-1;
//			for(int j=1;j<=n;j++) b[j]=lower_bound(lsh+1,lsh+top+1,a[j]-dep[j])-lsh;//cout<<b[j]<<" \n"[j==n];
//			continue;
			for(int j=1;j<=top;j++) dp[j]=1;
			for(auto v:vc[i]){
				for(auto u:oper[v]) ncnt[b[u]]++;
				for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=1ll*dp[b[u]]*(ncnt[b[u]]+1)%mod,add(ans,mod-ncnt[b[u]]),ncnt[b[u]]=0;
			}
			for(int j=1;j<=top;j++) dp[j]--,add(ans,dp[j]);
//			cout<<i<<" "<<ans<<"\n";
			for(auto v:vc[i]){
				for(auto u:oper[v]) ncnt[b[u]]++;
				for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=(1ll*(dp[b[u]]+1)*inv[ncnt[b[u]]+1]+mod-1)%mod,ncnt[b[u]]=0;
//				for(int j=1;j<=top;j++) cout<<dp[j]<<" "; cout<<"\n";
				dfs3(v,i);
//				cout<<i<<" "<<v<<" "<<ans<<"\n";
				for(auto u:oper[v]) ncnt[b[u]]++;
				for(auto u:oper[v]) if(ncnt[b[u]]) dp[b[u]]=(1ll*(dp[b[u]]+1)*(ncnt[b[u]]+1)+mod-1)%mod,ncnt[b[u]]=0;
			}
		}
		cout<<ans<<"\n";
		return ;
	}
}
signed main(){
//	freopen("test.in","r",stdin);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	pw[0]=1; for(int i=1;i<=2000;i++) pw[i]=pw[i-1]*2%mod;
	for(int i=0;i<=2000;i++) ipw[i]=qp(pw[i],mod-2);
	for(int i=1;i<=2000;i++) inv[i]=qp(i,mod-2);
	int T; cin>>T; while(T--) solve(); 
	return 0;
}