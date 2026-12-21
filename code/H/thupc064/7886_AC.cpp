#include <bits/stdc++.h>

using namespace std;

#define debug(args...) fprintf(stderr, args)

typedef long long ll;

#define REP(i, l, r) for(int i = (l), i##_end = (r); i <= i##_end; ++i)
#define FOR(i, l, r) for(int i = (l), i##_end = (r); i <  i##_end; ++i)
#define PER(i, l, r) for(int i = (l), i##_end = (r); i >= i##_end; --i)
#define DFR(i, l, r) for(int i = (l), i##_end = (r); i >  i##_end; --i)
 
template<class T>T Min(const T &a, const T &b) {return a < b ? a : b;}
template<class T>T Max(const T &a, const T &b) {return a > b ? a : b;}
template<class T>bool Chkmin(T &a, const T &b) {return a > b ? a = b, 1 : 0;}
template<class T>bool Chkmax(T &a, const T &b) {return a < b ? a = b, 1 : 0;}


const int N = 2e6 + 5;
const ll inf=4e18;
int n;
//{x_i, x_i-a_i}
vector<int> tr[N];
ll l[N],r[N],minf[N];
ll a[N];
void dfs(int u,int prt){
	bool leaf=1;
	int son = tr[u].size();
	for(int &v: tr[u]) if(v!=prt) {
		dfs(v, u);
//		cerr<<"cqwe "<<minf[v]<<'\n';
		minf[u]+=minf[v];
		leaf=0;
	}
//	if(u==1)
//	cerr<<"qwe "<<minf[u]<<'\n';
	if(leaf){
		minf[u]=l[u]=r[u]=abs(a[u]);
		return;
	}
	vector<ll> vec;
	vec.push_back(-inf),vec.push_back(-inf),vec.push_back(-inf);
	for(int&v:tr[u])if(v!=prt) vec.push_back(l[v]-abs(a[u]-a[v])), vec.push_back(r[v]+abs(a[u]-a[v]));
	sort(vec.begin(),vec.end(),greater<>());
	ll V=0;
	if(u==1) {
		V=max(abs(a[u]),vec[2]);
//		cerr<<"hdfsjsdfngjsdffffffffb   "<<V<<'\n';
	}
	else {
		V=l[u]=max(abs(a[u]),vec[1]), r[u]=max(abs(a[u]),vec[0]);
	}
//	cerr<<"awa  "<<minf[u]<<'\n';
//	if(u!=1)assert(son==tr[u].size()-1);
	minf[u]+=(2ll-son)*V;
//	cerr<<(2ll-son)*V<<'\n';
	
//	cerr<<V<<'\n';
//	cerr << "awqwejjzn " << minf[u]<<'\n';
	
	for(auto&v: tr[u]) if(v!=prt) {
		ll L=l[v]-abs(a[u]-a[v]),R=r[v]+abs(a[u]-a[v]);
		minf[u]+=abs(a[u]-a[v]);
//		cerr<<V<<' '<<L<<' '<<R<<'\n'; 
		if(V<L)minf[u]+=L-V;
		if(V>R)minf[u]+=V-R;
	}
	
//	cerr<<u<<' '<<l[u]<<' '<<r[u]<<' '<<minf[u]<<'\n';
} 
void Solve() {
	cin>>n;REP(i,1,n)cin>>a[i];REP(i,1,n-1){int u,v;cin>>u>>v;tr[u].push_back(v),tr[v].push_back(u);}
	if(n==1){
		cout<<abs(a[1])<<'\n';
		return;
	}
	dfs(1,0);
	if(n==1){
		cout<<abs(a[1])<<'\n';
//		return;
	}
	else
		cout<<minf[1]/2ll<<'\n';
	REP(i,1,n) tr[i].clear(),minf[i]=0,l[i]=r[i]=0;
}
int main() {
#ifdef Ace
	freopen("a.in", "r", stdin);
	freopen("a.out", "w", stdout);
#endif
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	int cases;cin>>cases;while(cases--)Solve();
	return 0;
}