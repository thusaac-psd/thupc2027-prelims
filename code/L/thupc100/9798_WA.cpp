#include <bits/stdc++.h>
using ll = long long;
// #define N 1000010

using namespace std;
const ll mod = 1e9+7;
const ll inv2 = (mod+1)/2;
void add(ll &x,ll y){
	x=(x+y)%mod;
}



vector<ll> b[2010];
ll n,K,D,a[2010],Rt,A[2010];
ll Q[2010],tot=0,ans=0;

ll f0[2010],sf0[2010];
void dfs0(ll x,ll dep,ll faa){
	sf0[x]=0;
	f0[x]=0;

	for(ll &v:b[x])if(v!=faa){
		dfs0(v,dep+1,x);
		add(sf0[x],sf0[v]);
	}

	if(A[x] == dep) {
		f0[x] = (sf0[x]+1)%mod;
		add(sf0[x],f0[x]);
	}
}


ll shuok[2010],f[2010],pref[2010];
void dfs1(ll x,ll dep,ll faa){
	shuok[x] = 0;
	Q[tot++] = x;

	pref[x] = 0;
	for(ll &v:b[x]) if(v!=faa){
		dfs1(v,dep+1,x);
		add(pref[x],pref[v]);
	}

	f[x]=0;
	for(ll &v:b[x]) if(v!=faa){
		add(f[x],shuok[v]*(pref[x]-pref[v]+mod)%mod);
	}
	// cout<<x<<" : "<<f[x]<<endl;

	// if 2 ok node come, count twice.
	ll Sumoknode = 0;
	for(ll &v:b[x])if(v!=faa){
		add(Sumoknode , shuok[v]);
	}
	ll An=0;
	for(ll &v:b[x])if(v!=faa){
		add(An , mod-(Sumoknode-shuok[v]+mod)*shuok[v]%mod);
	}
	An = An*inv2%mod;
	add(f[x],mod+An);
	// cout<<x<<" : "<<f[x]<<endl;


	if(A[x] == dep+K) {
		add(f[x],1);
		if(dep >= D-1)
			shuok[Q[dep-(D-1)]]++;
	}
	// this one trans to upper father , not faa.
	// add(pref[x],f[x]);
	if(dep >= D-1) 
		add(pref[Q[dep-(D-1)]] , f[x]);

	add(ans,f[x]);


	tot--;
}


void dfs2(ll x,ll dep,ll faa){
	if(x!=Rt && A[x] == dep+K) add(ans,1);
	for(ll &v:b[x])if(v!=faa){
		dfs2(v,dep+1,x);
	}
}

void solve(){

	cin>>n>>K;
	for(ll i=1;i<=n;i++) {
		vector<ll>().swap(b[i]);
	}
	for(ll i=1;i<n;i++) {
		ll u,v;
		cin>>u>>v;
		b[u].push_back(v);
		b[v].push_back(u);
	}

	for(ll i=1;i<=n;i++) cin>>a[i];
	ans=0;

	while(1){
		ll x=1;
		for(ll i=2;i<=n;i++) if(a[i] < a[x]) x=i;
		if(a[x] > 1e17) break;

		Rt = x;
		for(ll i=1;i<=n;i++) A[i] = a[i]-a[x];

		// solve

		if(K==0) {
			dfs0(Rt,0,0);
			add(ans,f0[Rt]);
		}
		else if(K<0 && (-K)%2==0) {
			add(ans,1);
			D = (-K)/2;
			dfs1(Rt,0,0);
		}
		else {
			// simple 1,2 node
			add(ans,1);
			dfs2(Rt,0,0);
		}

		// cout<<"calcing : "<<x<<" "<<ans<<endl;

		a[x] = 1e18; // not chose it anymore.
	}



	cout<<ans<<endl;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int T=1;
	cin>>T;
	while(T--) solve();


	return 0;
}
/*






*/