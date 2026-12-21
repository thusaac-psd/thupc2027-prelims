#include <bits/stdc++.h>
using ll = long long;
// #define N 1000010

using namespace std;
const ll mod = 1e9+7;
const ll inv2 = (mod+1)/2;
void add(ll &x,ll y){
	x=(x+y)%mod;
}

ll pow2[2010];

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
	Q[tot++] = x;

	ll Sumf=0;
	for(ll &v:b[x]) if(v!=faa){
		dfs1(v,dep+1,x);
		add(Sumf,pref[v]);
	}
	add(pref[x],Sumf);
	// ll Sumoknode = 0;
	// for(ll &v:b[x])if(v!=faa){
	// 	add(Sumoknode , shuok[v]);
	// }

	// for(ll &v:b[x]) if(v!=faa){
	// 	add(f[x] , (pow2[Sumoknode-shuok[v]]-1+mod) 
	// 		* (pref[v]-shuok[v]+mod)%mod);
	// }
	// add(f[x] , pow2[Sumoknode]-1-Sumoknode+mod);

	// for(ll &v:b[x]) if(v!=faa){
	// 	add(f[x],shuok[v]*(Sumf-pref[v]+mod)%mod);
	// }


	array<array<ll,2>,2> F;
	F[0][0] = 1;
	F[1][0] = 0;
	F[0][1] = 0;
	F[1][1] = 0;
	 //{{1,0},{0,0}};
	for(ll &v:b[x]) if(v!=faa){
	// assert(pref[v] >= shuok[v]);
		auto G = F;
		ll w;

		w = pref[v]-shuok[v]+mod;
		add(G[1][0],F[0][0]*w%mod);
		add(G[1][1],F[0][1]*w%mod);
		// add(G[1][0],F[1][0]*w%mod);
		// add(G[1][1],F[1][1]*w%mod);

		// w = pref[v]-shuok[v]+mod;
		w = shuok[v];
		add(G[0][1],F[0][0]*w%mod);
		add(G[0][1],F[0][1]*w%mod);
		add(G[1][1],F[1][0]*w%mod);
		add(G[1][1],F[1][1]*w%mod);

		F=G;
	}

	f[x] = (F[0][1]+F[1][1])%mod;


	for(ll &v:b[x]) if(v!=faa){
		add(f[x],mod-shuok[v]);
	}

	// cout<<Rt<<" "<<x<<" "<<f[x]<<endl;

	// // if 2 ok node come, count twice.
	// ll An=0;
	// for(ll &v:b[x])if(v!=faa){
	// 	add(An , (Sumoknode-shuok[v]+mod)*shuok[v]%mod);
	// }
	// An = An*inv2%mod;


	// add(f[x],mod-An);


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

// ll shuok[2010],f[2010],pref[2010];
			for(ll i=0;i<=n;i++) {
				shuok[i] = f[i] = pref[i] = 0;


			}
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
		// for(ll i=1;i<=n;i++) cout<<A[i]<<" ";
		// cout<<endl;

		a[x] = 1e18; // not chose it anymore.
	}



	cout<<ans<<endl;
}

int main(){

	// freopen("data.in","r",stdin);
	// freopen("data.out","w",stdout);


	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	pow2[0] = 1;
	for(ll i=1;i<=2000;i++) pow2[i] = pow2[i-1]*2%mod;

	int T=1;
	cin>>T;
	while(T--) solve();


	return 0;
}
/*
1 : 3
2 : 9
3 : 1
4 : 2
5 : 1
6 : 2
7 : 1
8 : 6
9 : 8
10 : 3
11 : 1
12 : 2
13 : 2
14 : 2
15 : 2
16 : 1


1
7 -2
1 2 2 3
1 4 4 5
1 6 6 7
0 0 0 0 0 0 0 



1
12 -2
1 2
2 3
2 4
3 5
2 6
6 7
2 8
4 9
9 10
8 11
6 12
8 1 2 2 0 6 6 2 0 8 2 3 

Ans = 26;

1 : 1
2 : 1
3 : 8
4 : 4
5 : 2
6 : 2
7 : 1
8 : 2
9 : 2
10 : 1
11 : 1
12 : 1




1
8 -4
1 2
1 3
3 4
4 5
1 6
6 7
7 8
-6 0 1 -1 -6 2 -5 -4 
Ans = 10;


1
8 -4
1 2
1 3
2 4
1 5
3 6
5 7
6 8
4 5 1 6 7 0 6 7 
Ans = 13;


1
18 -4
1 2
1 3
3 4
3 5
4 6
3 7
5 8
2 9
4 10
1 11
3 12
8 13
5 14
13 15
15 16
9 17
2 18
8 3 0 6 5 8 0 8 7 7 2 0 1 6 3 3 7 4 


*/