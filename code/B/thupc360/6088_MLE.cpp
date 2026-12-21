#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>
#define p 10000000000000061ll
#define base 131ll
#define M 15000009
#define ll long long
#define N 150009
#define pb push_back
using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;
bool Mbe;
int n,m=0x3f3f3f3f,tot;
string s[N];
vector<ll> f[N],g[N];
ll pw[M];
__gnu_pbds::gp_hash_table<ll,int> id;
struct GPH{
	vector<int> G[N+M];
	bitset<N+M> vis;
	int cnt=0;
	void dfs(int u){
		vis[u]=1;if(u<=n)++cnt;
		for(int v:G[u])if(!vis[v]){
			dfs(v);
		}
	}
	void add(int x,int y){
		G[x].pb(y);
		if(vis[x]&&!vis[y])dfs(y);
	}
	bool chk(){return cnt==n;}
	void init(){
		cnt=0;
		for(int i=1;i<=tot;i++){
			vector<int>().swap(G[i]);
			vis[i]=0;
		}
	}
} T;
bool Med;
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>s[i];int t=s[i].size();m=min(m,t);
		f[i].resize(t+1);g[i].resize(t+1);
		pw[0]=1;for(int j=1;j<t;j++)pw[j]=pw[j-1]*base%p;
		f[i][0]=g[i][0]=0;
		for(int j=1;j<=t;j++){
			f[i][j]=(f[i][j-1]*base+s[i][j-1])%p;
			g[i][j]=(g[i][j-1]+pw[j-1]*s[i][t-j])%p;
		}
	}
	int ans=m;
	T.dfs(1);
	for(int _=m;~_;--_){
		if(!_){cout<<0<<"\n";return 0;}
		for(int i=1;i<=n;i++){
			ll x=f[i][_];
			if(!id[x])id[x]=++tot;
		}
		for(int i=1;i<=n;i++){
			ll x=f[i][_],y=g[i][_];
			int v=-1;
			if(id.find(y)!=id.end())v=id[y];
			int u=id[x];
			T.add(i,u);if(~v)T.add(v,i);
		}
		if(T.chk()){ans=_;break;}
	}
	T.init();T.dfs(1);
	for(int _=m;~_;--_){
		if(!_){cout<<0<<"\n";return 0;}
		for(int i=1;i<=n;i++){
			ll x=f[i][_],y=g[i][_];
			int v=-1;
			if(id.find(y)!=id.end())v=id[y];
			int u=id[x];
			T.add(u,i);if(~v)T.add(i,v);
		}
		if(T.chk()){ans=min(ans,_);break;}
	}
	cout<<ans<<"\n";return 0;
}