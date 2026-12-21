#include <bits/stdc++.h>
using ll = long long;
#define N 4000010

using namespace std;
const ll mod = 998244353;


vector <ll> B[N];
ll n,a[N],s1[N],sn1[N],ans,b[N];
ll g[N];


void dfs1(ll x,ll faa){
	b[x] = a[x]-a[faa];
	for(ll &v:B[x])if(v!=faa) dfs1(v,x);
}


void refresh(ll &v,ll &mx,ll &lmx) {
	if(v >=	mx) {
		lmx = mx;
		mx=v;
	}
	else if(v>lmx) lmx = v;
}

void dfs2(ll x,ll faa){

	if(b[x] > 0) sn1[x] = b[x];
	if(b[x] < 0) s1[x] = -b[x];

	// if(b[x] > 0) s1[x] = b[x];
	// if(b[x] < 0) sn1[x] = -b[x];
	// this is wrong. 
	// sv1 : v need +1

	ll sv1=0,svn1=0,lsv1=0,lsvn1=0;
	array<ll,3> A = {0,0,0};
	for(ll &v:B[x]) if(v!=faa) {
		dfs2(v,x);

		refresh(s1[v],sv1,lsv1);
		refresh(sn1[v],svn1,lsvn1);

		if(s1[v] == sv1) A = {s1[v],sn1[v],g[v]};
	}

	// cout<<"dfs "<<x<<" : \n";

	// no ! what if father dont need it anymore?
	// {
		// auto [f1,fn1,g1] = A;
		// ll w = min(g1,min(f1-lsv1,fn1-lsvn1));
		// w=max(w,(ll)0);

		// ans+=w;
		// sv1-=w;
		// svn1-=w;

	// }

	auto [f1,fn1,g1] = A;
	g1 = min(g1,min(f1-lsv1,fn1-lsvn1));
	g1 = max(g1,(ll)0);
	

	g[x]=0;
	if(sn1[x] &&sv1-g1) {
		g[x] = min(sv1-g1,sn1[x]);
	}
	if(s1[x] && svn1-g1) {
		g[x] = min(s1[x],svn1-g1);
	}

	g[x] += g1;

	s1[x] += sv1;
	sn1[x] += svn1;

	// cout<<s1[x]<<" "<<sn1[x]<<" "<<g[x]<<endl;

	if(x==1) {
		ans+=g[x];
		s1[x]-=g[x];
		sn1[x]-=g[x];

		ans+=s1[x];
		ans+=sn1[x];
		s1[x]=sn1[x]=0;
	}

}


void solve(){

	cin>>n;
	for(ll i=1;i<=n+n;i++) {
		vector<ll>().swap(B[i]);
		a[i]=s1[i]=sn1[i] = 0;
		g[i]=b[i]=0;
	}
	ans=0;
	
	for(ll i=1;i<=n;i++) cin>>a[i];
	for(ll i=1;i<n;i++) {
		ll u,v;
		cin>>u>>v;
		B[u].push_back(v);
		B[v].push_back(u);
	}
	for(ll i=1;i<=n;i++) {
		B[i].push_back(i+n);
		B[i+n].push_back(i);
	}

	if(n==1) {
		cout<<abs(a[1])<<"\n";
		return ;
	}

	dfs1(n+1,0);
	dfs2(n+1,0);

	cout<<ans<<"\n";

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




/*
void dfs2(ll x,ll faa){
	if(b[x] < 0) {
		ll w = min(abs(b[x]),s1[x]);
		b[x]+=w;
		s1[x]-=w;
	}
	if(b[x]>0) {
		ll w = min(b[x],sn1[x]);
		b[x]-=w;
		sn1[x]-=w;
	}

	if(b[x]<0) {
		// + w
		ll w = -b[x];
		ans+=w;
		sn1[x] += w;
	}
	if(b[x]>0) {
		// -w
		ll w = b[x];
		ans+=w;
		s1[x] += w;
	}

	for(ll &v:B[x])if(v!=faa){
		s1[v] = s1[x];
		sn1[v] = sn1[x];
		dfs2(v,x);
	}


}
*/

/*
void dfs2(ll x,ll faa){

	ll Ans1=0,Ansn1=0;
	if(b[x] > 0) s[x] = b[x];
	if(b[x] < 0) sn1[x] = -b[x];

	for(ll &v:B[x]) if(v!=faa){
		dfs2(v,x);

		s1[x] -= min(s1[x],Ans1);
		sn1[x] -= min(sn1[x],Ansn1);

		if(s1[x]) {
			if(!s[x]) s[x]+=s1[x];
			else {
				ll w = s1[x];
				Ans1+=w;
				ans+=w;

			}
		}

	}



}*/

