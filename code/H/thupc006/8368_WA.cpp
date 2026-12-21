#include <iostream>
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <vector>
#define ll long long
using namespace std;
const ll N=2e5+10;
const ll INF=1e9;
ll rst[N],pls[N],mns[N],a[N];
vector<ll> e[N];
void dfs(ll u,ll f){
	ll lz=e[u].size();
	pls[u]=mns[u]=rst[u]=0;
	if(lz==1&&e[u][0]==f){
		if(a[u]<0) mns[u]=-1LL*a[u];
		else pls[u]=a[u];
		return;
	}
	else{
		ll mxpls=-1,mxmns=-1;
		for(ll i=0;i<lz;i++){
			ll v=e[u][i];if(v==f) continue;
			dfs(v,u); 
			mxpls=max(mxpls,pls[v]);
			mxmns=max(mxmns,mns[v]); 
			rst[u]+=rst[v];
		}
		if(a[u]==0) pls[u]=mns[u]=max(mxpls,mxmns);
		if(a[u]>0){
			if(a[u]>=mxpls) pls[u]=a[u];
			if(a[u]<mxpls){
				if(mxmns>=mxpls-a[u]){
					pls[u]=mxpls;
					mns[u]=mxpls-a[u];
				}
				else{
					pls[u]=mxmns+a[u];
					mns[u]=mxmns;
				}
			}
		}
		if(a[u]<0){
			if(-1LL*a[u]>=mxmns) mns[u]=-1LL*a[u];
			if(-1LL*a[u]<mxmns){
				if(mxpls>=mxmns+a[u]){
					mns[u]=mxmns;
					pls[u]=mxmns+a[u];
				}
				else{
					mns[u]=mxpls-a[u];
					pls[u]=mxpls;
				}
			}
		}
		for(ll i=0;i<lz;i++){
			ll v=e[u][i];if(v==f) continue;
			if(pls[v]>pls[u]) rst[u]+=pls[v]-pls[u];
			if(mns[v]>mns[u]) rst[u]+=mns[v]-mns[u]; 
		}
	}
} 
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	ll T,n;cin>>T;
	while(T--){
		cin>>n;
		for(ll i=1;i<=n;i++){
			cin>>a[i];a[i]*=-1LL;
		}
		for(ll i=1;i<n;i++){
			ll u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(n==1){
			cout<<max(a[1],-1LL*a[1])<<"\n";
			continue;
		}
		dfs(1,0);
		cout<<pls[1]+mns[1]+rst[1]<<"\n";
		for(ll i=1;i<=n;i++) e[i].clear();
	} 
	return 0;
} 
/*
3
5
2
5
5
4000000000
0

7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

*/ 