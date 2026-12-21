#include<bits/stdc++.h>
#define N 1000005
#define mod 1000000007
#define ll long long 

int n,k;
using std::vector;
vector<int>G[N];
int a[N];
int dep[N];

inline void dfs(int u,int fa){
	dep[u] = dep[fa] + 1;
	for(auto v : G[u])if(v != fa)dfs(v,u);
}

int cr[N];
int rt;
int st[N],top;
int cnt[N];// == -k/2
ll f[N];

inline void df5(int u,int fa){
	// std::cout<<u<<" "<<fa<<"\n";
	st[++top] = u;
	if((a[u] > a[rt] || (a[u] == a[rt])) && u > rt)
	if(a[u] - a[rt] == dep[u] - 1 + k)
	cr[u] = 1;
	if(k != 0 && cr[u])++cnt[st[top + k / 2 + 1]];
	for(auto v : G[u])if(v != fa)df5(v,u);
	ll s0,s1;s0 = 0;s1 = 1;
	//s1 all == -k/2
	//s0 only one 
 	for(auto v : G[u]){
		if(v == fa)continue;
		//trans
		if(k == 0){s0 = (s0 + f[v]) % mod;}
		else{s0 = ((s0 * (1 + cnt[v])) % mod + s1 * f[v] % mod) % mod;s1 = 1ll * s1 * (cnt[v] + 1) % mod;}
	}
	if(k == 0){
		if(cr[u])(f[u] = 2ll * s0 + 1) %= mod;
		else f[u] = s0;
	}else{
		f[u] = (s0 + s1 - 1 + mod) % mod;
	}
	// std::cout<<rt<<" "<<u<<" "<<cr[u]<<" "<<s0<<" "<<s1<<" "<<f[u]<<"\n";
	--top;
}

inline void solve(){
	scanf("%d%d",&n,&k);for(int i = 1;i <= n;++i)G[i].clear();
	for(int i = 1;i < n;++i){
		int x,y;
		scanf("%d%d",&x,&y);
		G[x].push_back(y);G[y].push_back(x);
	}
	for(int i = 1;i <= n;++i)scanf("%d",&a[i]);	
	ll ans = n;
	if(k > 0 || std::abs(k) % 2 == 1){
		for(int i = 1;i <= n;++i){
			dfs(i,0);
			for(int j = i + 1;j <= n;++j)
			if(dep[j] - 1 + k == std::abs(a[i] - a[j]))ans = (ans + 1) % mod;
		}
		std::cout<<ans<<"\n";
		return;
	}
	for(int i = 1;i <= n;++i){
		dfs(i,0);
		for(int j = 1;j <= n;++j)f[j] = 0,cnt[j] = 0,cr[j] = 0;
 		rt = i;
 		df5(i,0);
 		ans = (ans + f[rt]) % mod;
	}	
	std::cout<<ans<<"\n";
}

int main(){
	int _;
	scanf("%d",&_);
	while(_ -- )solve();
}