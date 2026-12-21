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
int dis[2010],bl[2010];
inline void dfs3(int x,int fa,int d,int T){
	dis[x]=d,bl[x]=T;
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
		dfs3(e[x][i],x,d+1,T);
	}
}
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
__gnu_pbds::gp_hash_table<int,int,custom_hash>mpa,Ta[2010],mpb,Tb[2010];
int id[2010];
inline bool cmp(int x,int y){
	return a[x]<a[y];
}
inline void solve(){
	cin>>n>>k,ans=0;
	for(int i=1;i<=n;i++) e[i].clear(),id[i]=i;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	for(int i=1;i<=n;i++) cin>>a[i];
	sort(id+1,id+n+1,cmp);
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
		int TTT=1e9,PPP=2e9+1,ans2=0; 
		for(int p=1;p<=n;p++){
			for(int i=0;i<e[p].size();i++)
				dfs3(e[p][i],p,1,e[p][i]),Ta[e[p][i]].clear(),Tb[e[p][i]].clear();
//			int c=0; 
//			for(int i=1;i<=n;i++){
//				for(int j=1;j<=n;j++) for(int k=1;k<=n;k++){
//					if(i!=p && j!=p && k!=p && bl[i]!=bl[j] && bl[j]!=bl[k] && bl[k]!=bl[i]){
//						if(dis[i]==t && dis[i]+a[i]==dis[j]+a[j] && dis[i]-a[i]==dis[k]-a[k]) ans2++,c++;
//					}
//				}
//			} 
//			cout<<c<<"\n";

//			mpa.clear(),mpb.clear();
//			for(int i=1;i<=n;i++) if(i!=p)
//				mpa[a[i]+dis[i]]++,mpb[a[i]-dis[i]]++,
//				Ta[bl[i]][a[i]+dis[i]]++,Tb[bl[i]][a[i]-dis[i]]++;
//			for(int i=1;i<=n;i++) if(i!=p && dis[i]==t){
//				ans2=(ans2
//				+(mpa[a[i]+dis[i]]-Ta[bl[i]][a[i]+dis[i]])*(mpb[a[i]-dis[i]]-Tb[bl[i]][a[i]-dis[i]])
//				);
//				for(int j=0;j<e[p].size();j++) if(e[p][j]!=bl[i]) 
//					ans2-=Ta[e[p][j]][a[i]+dis[i]]*Tb[e[p][j]][a[i]-dis[i]];
//			}
	
			mpa.clear(),mpb.clear();
			for(int i=1;i<=n;i++) if(i!=p)
				mpb[a[i]-dis[i]]++,Tb[bl[i]][a[i]-dis[i]]++;
			for(int I=1;I<=n;I++){
				int i=id[I];
				if(i!=p) mpb[a[i]-dis[i]]--; 
				if(i!=p) Tb[bl[i]][a[i]-dis[i]]--; 
				if(i!=p && dis[i]==t){
					ans2=(ans2+(mpa[a[i]+dis[i]]-Ta[bl[i]][a[i]+dis[i]])*(mpb[a[i]-dis[i]]-Tb[bl[i]][a[i]-dis[i]])%mod)%mod;
//					if(p==6) cout<<mpa[a[i]+dis[i]]<<" "<<mpb[a[i]-dis[i]]<<"\n";
					for(int j=0;j<e[p].size();j++) if(e[p][j]!=bl[i]){
						ans2-=Ta[e[p][j]][a[i]+dis[i]]*Tb[e[p][j]][a[i]-dis[i]];
//						if(p==6) cout<<Ta[e[p][j]][a[i]+dis[i]]<<" "<<Tb[e[p][j]][a[i]-dis[i]]<<" -\n";
					}
						
				}
				if(i!=p) mpa[a[i]+dis[i]]++; 
				if(i!=p) Ta[bl[i]][a[i]+dis[i]]++;
			}
//			cout<<ans2<<" "<<e[p].size()<<"\n"; 
		}
		cout<<(ans+ans2%mod+mod)%mod<<"\n"; 
//		cout<<ans<<" "<<ans2<<"\n";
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