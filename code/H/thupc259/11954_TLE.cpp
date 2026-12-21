#include<bits/stdc++.h>
#include<cassert>
#define maxn 2050100
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define int long long
inline ll sqr(ll x){return x*x;}
inline ll min(ll x,ll y){return x+=(y<x)*(y-x);}
inline ll max(ll x,ll y){return x+=(x<y)*(y-x);}
inline ll min(ll x,ll y,ll z){return min(min(x,y),z);}
inline ll max(ll x,ll y,ll z){return max(max(x,y),z);}
using namespace std;
mt19937_64 yrand((std::chrono::high_resolution_clock::now()).time_since_epoch().count());
const int Mod=998244353,N=2e5,inf=(int)1e18+7,Inv=(Mod+1)/2,Blen=1000,V=1e9;
inline int reduce(int x){return x-(x>=Mod)*Mod;}
inline int reduce(int x,int Mod){return x-(x>=Mod)*Mod;}

int n,a[maxn],f[maxn],g[maxn][2];
vector<int>e[maxn];
void dfs(int x,int lst){
	f[x]=0;
	for(int i:e[x]) if(i!=lst){
		dfs(i,x);
		f[x]+=f[i];
	}
	auto check=[&](int k)->int{
		int sum=0;
		sum+=k+k-a[x];
		for(int i:e[x]) if(i!=lst){
			int del=max(0,min(g[i][1]-g[i][0],min(k-g[i][0],k-a[x]-(g[i][0]-a[i]))));
			sum-=min(g[i][0]+del,k)+min(g[i][0]-a[i]+del,k-a[x])-del;
		}
		return sum;
	};
	int l=max(0,a[x])+1,r=inf;
	while(l<=r){
		int mid=l+r>>1;
		if(check(mid)-check(mid-1)>0) g[x][0]=mid-1,r=mid-1;
		else l=mid+1;
	}
	l=max(0,a[x])+1,r=inf;
	while(l<=r){
		int mid=l+r>>1;
		if(check(mid)-check(mid-1)>1) g[x][1]=mid-1,r=mid-1;
		else l=mid+1;
	}
	f[x]+=g[x][0]+g[x][0]-a[x];
	for(int i:e[x]) if(i!=lst){
		int del=max(0,min(g[i][1]-g[i][0],min(g[x][0]-g[i][0],g[x][0]-a[x]-(g[i][0]-a[i]))));
		f[x]-=min(g[i][0]+del,g[x][0])+min(g[i][0]-a[i]+del,g[x][0]-a[x])-del;
	}
}
inline void solve(int){
	for(int i=1;i<=n;i++) e[i].clear();
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
	dfs(1,0);
	cout<<f[1]<<'\n';
}
signed main(){
	// #define FILE "test"
	#ifdef LOCAL
	assert(freopen("test.in","r",stdin));
	assert(freopen("test.out","w",stdout));
	#elif !defined(ONLINE_JUDGE)&&defined(FILE)
	assert(freopen(FILE".in","r",stdin));
	assert(freopen(FILE".out","w",stdout));
	#endif
	ios::sync_with_stdio(0),cin.tie(0);
	// init();
	signed T=1;
	cin>>T;
	for(int Tid=0;Tid<T;Tid++) solve(Tid);
	cerr<<"Time: "<<clock()*1000/CLOCKS_PER_SEC<<" ms\n";
	return 0;
}