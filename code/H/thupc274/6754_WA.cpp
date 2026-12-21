#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
typedef __int128 lll;
typedef long double ld;
const int maxn=1e9+7;
ll T,n,a[2222222],x,y,f[2222222];
std::vector<ll> v[2222222];
ll fa[2222222];
void init(){
	for(int i=0;i<=n+2;i++){
		v[i].clear();
		f[i]=0;
	}
}
void dfs(ll k,ll last){
	fa[k]=last;
	f[k]=std::max(a[k],0ll);
	for(int i=0;i<(int)v[k].size();i++){
		ll to=v[k][i];
		if(to==last)continue;
		dfs(to,k);
		f[k]=std::max(f[k],f[to]);
	}
}
void SOLVE(){
	std::cin>>n;
	init();
	for(int i=1;i<=n;i++){
		std::cin>>a[i];
	}
	for(int i=1;i<n;i++){
		std::cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1,0);
	ll sf=0,sa=0;
	for(int i=2;i<=n;i++){
		sf+=f[i];
	}
	for(int i=1;i<=n;i++){
		sa+=a[i];
	}
	ll ans=sf-sa;
	ll mx=0,smx=0;
	for(ll to:v[1]){
		if(f[to]>mx){
			smx=mx; mx=f[to];
		}else if(f[to]>smx){
			smx=f[to];
		}
	}
	smx=std::max(smx,std::max(a[1],0ll));
	ans+=smx*2;
	ll w=0;
	for(ll to:v[1]){
		w+=std::max(0ll,f[to]-smx);
	}
	ans+=w;
	std::cout<<ans<<"\n";
}
int main()
{
 	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cin>>T;while(T--)SOLVE();
	return 0;
}
