#include <bits/stdc++.h>
using namespace std;
#define rep(i,a,n) for (int i=(a);i<(n);i++)
#define per(i,a,n) for (int i=(n)-1;i>=(a);i--)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second
#define SZ(x) ((int)(x).size())
typedef vector<int> VI;
typedef basic_string<int> BI;
typedef long long ll;
typedef pair<int,int> PII;
typedef double db;
mt19937_64 mrand(1); 
const ll mod=1000000007;
int rnd(int x) { return mrand() % x;}
ll powmod(ll a,ll b) {ll res=1;a%=mod; assert(b>=0); for(;b;b>>=1){if(b&1)res=res*a%mod;a=a*a%mod;}return res;}
ll gcd(ll a,ll b) { return b?gcd(b,a%b):a;}
// head

const int N=2010000;
int n,rt;
int a[N];
vector<PII> e[N];
ll md;

void dfs(int u,int f,ll dep) {
	if (f!=0&&dep+abs(a[u])>md) {
		md=dep+abs(a[u]);
		rt=u;
	}
	for (auto [v,w]:e[u]) if (v!=f) dfs(v,u,dep+w);
}
void solve() {
	scanf("%d",&n);
	rep(i,1,n+1) scanf("%d",&a[i]),e[i].clear();
	if (n==1) {
		printf("%d\n",abs(a[1]));
		return;
	}
	rep(i,1,n) {
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].pb(mp(v,abs(a[u]-a[v])));
		e[v].pb(mp(u,abs(a[u]-a[v])));
	}
	md=-1;
	dfs(1,0,abs(a[1]));
	md=-1;
	dfs(rt,0,abs(a[rt]));
	printf("%lld\n",md/2);
}

int _;
int main() {
	for (scanf("%d",&_);_;_--) {
		solve();
	}
}