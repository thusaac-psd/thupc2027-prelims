#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define print(arr,n) { cerr<<#arr<<": ";\
for(int ind=0;ind<=(n);ind++) cerr<<arr[ind]<<' '; cerr<<'\n'; }
using namespace std;
const int inf=0x3f3f3f3f,N=2000005;
const ll INF=0x3f3f3f3f3f3f3f3f;
int n;
ll a[N],f[N],g[N],h[N],ans;
vector<int> v[N];
void dfs(int x,int fa){
	for(int y:v[x]){
		if(y==fa) continue;
		dfs(y,x);
	}
	ans+=abs(a[x]);
	ll mx=0,ms=0,sum=0;
	for(int y:v[x]){
		if(y==fa) continue;
		ll dt,w1,w2;
		auto ins=[&](ll w){
			sum+=w;
			if(w>ms){
				if(w>=mx) ms=mx,mx=w;
				else ms=w;
			}
		};
		if(a[x]>=0){
			dt=min(f[y],a[x]);
			ans-=dt;
			w1=f[y]-dt,w2=g[y];
			// ins(f[y]-dt),ins(g[y]),ins(h[y]);
		}else{
			dt=min(g[y],-a[x]);
			ans-=dt;
			w1=f[y],w2=g[y]-dt;
			// ins(f[y]),ins(g[y]-dt),ins(h[y]);
		}
		if(w1<w2) swap(w1,w2);
		ins(w1+h[y]),ins(w2);
	}
	// debug("! %d %lld\n",x,ans);
	ans+=ms*2;
	ans-=sum-mx+ms;
	if(a[x]>=0) f[x]=a[x]+ms,g[x]=ms;
	else f[x]=ms,g[x]=-a[x]+ms;
	h[x]=mx-ms;
	// debug("%d: %lld %lld %lld, %lld %lld %lld %lld\n",
	// 	x,mx,ms,sum,f[x],g[x],h[x],ans);
}
void solve(){
	for(int i=1;i<=n;i++) v[i].clear();
	fill(f,f+n+1,0),fill(g,g+n+1,0),ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1,x,y;i<n;i++)
		cin>>x>>y,v[x].pb(y),v[y].pb(x);
	dfs(1,0);
	printf("%lld\n",ans);
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T; cin>>T;
	while(T--) solve();
	return 0;
}