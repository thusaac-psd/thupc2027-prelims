#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
#include <ext/pb_ds/exception.hpp>
#include <ext/pb_ds/hash_policy.hpp>
#include <ext/pb_ds/list_update_policy.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/trie_policy.hpp>
using namespace std;
#define int long long 
const int mod=1e9+7;
inline int power(int x,int y){
	if(y==0) return 1;
	int tot=power(x,y>>1);
	if(y&1) return tot*tot%mod*x%mod;
	else return tot*tot%mod;
}
int n,k,t,ans=0;
vector<int>e[2010];
int a[2010];
inline void dfs1(int x,int fa,int d,int T){
	if(x<T && abs(a[x]-a[T])==d+k) ans++;
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
		dfs1(e[x][i],x,d+1,T);
	}
}
inline void dfs2(int x,int fa,int d,int T,int cnt){
	if(a[x]-a[T]==d){
		cnt++;
		if(cnt>=2) ans=(ans+power(2,cnt-2)%mod)%mod;
	}
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
		dfs2(e[x][i],x,d+1,T,cnt);
	}
}
int cnt[4010],C,f[4010];
inline void dfs3(int x,int fa,int d,int T){
	if(d>=2*t && a[x]-d==a[T]-2*t && (d>2*t || x>T)) cnt[d]++,C++;
	int mul=1,mul2=1,sum=0,ccc=0;
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
		int TA=cnt[d+t],TB=C;
		dfs3(e[x][i],x,d+1,T);
		int ta=cnt[d+t]-TA;
		int tb=(C-TB-ta+f[e[x][i]])%mod;
		mul=mul*(1+ta+tb)%mod,mul2=mul2*(1+tb)%mod;
		sum=(sum+ta)%mod,ccc=(ccc+f[e[x][i]])%mod;
	} 
	if(d>=t) ans=(ans+(mul-mul2-sum+2*mod)%mod)%mod,ccc=(ccc+(mul-mul2-sum+2*mod)%mod)%mod;
	f[x]=ccc;
}
inline void solve(){
	cin>>n>>k,ans=0;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	for(int i=1;i<=n;i++) cin>>a[i];
	if(k>0){
		for(int i=1;i<=n;i++) dfs1(i,0,0,i);
		cout<<ans+n<<"\n";
		return;
	}
	else if(k==0){
		for(int i=1;i<=n;i++) dfs2(i,0,0,i,0);
		cout<<ans+n<<"\n";
		return;
	}
	else{
		ans=n; 
		for(int i=1;i<=n;i++) dfs1(i,0,0,i);
		if(k%2!=0){
			cout<<ans<<"\n";
			return;
		} 
		t=-k/2;
		for(int p=1;p<=n;p++){
			C=0;
			for(int i=1;i<=n;i++) cnt[i]=0;
			dfs3(p,0,0,p);
		}
		cout<<ans<<"\n";
		return;
	} 
}
signed main() {
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--) solve();
	return 0;
}
//brave 76 
//code by MoCaRabbit 