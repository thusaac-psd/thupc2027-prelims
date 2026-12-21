#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>
#define p 1145141919827ll
#define base 131ll
#define M 15000009
#define ll long long
#define N 150009
#define pb push_back
using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;	
int n,m=0x3f3f3f3f;
string s[N];
vector<ll> f[N],g[N];
ll pw[M];
__gnu_pbds::gp_hash_table<ll,ll> id;
vector<int> G[N<<1],G2[N<<1];
bitset<(N<<1)> vis;
int rt=0;
void dfs1(int u){
	vis[u]=1;
	for(int v:G[u])if(!vis[v])dfs1(v);
	rt=u;
}
void dfs2(int u){
	vis[u]=1;
	for(int v:G2[u])if(!vis[v])dfs2(v);
}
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
	for(int _=m;_;--_){
		int tot=0;id.clear();
		for(int i=1;i<=n;i++){
			ll x=f[i][_],y=g[i][_];
			if(!id[x])id[x]=++tot;
			if(!id[y])id[y]=++tot;
			int u=id[x],v=id[y];
			G[u].pb(v);G2[v].pb(u);
		}
		for(int i=1;i<=tot;i++)if(!vis[i])dfs1(i);
		for(int i=1;i<=tot;i++)vis[i]=0;dfs2(rt);
		bool flag=1;
		for(int i=1;i<=tot;i++)G[i].clear(),G2[i].clear(),flag&=vis[i],vis[i]=0;
		if(flag){cout<<_<<"\n";return 0;}
	}
	cout<<0<<"\n";
}