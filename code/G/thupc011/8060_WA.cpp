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

const int N=601000;
int n,m,s,l,vs[N],vt[N],f[N];
array<int,3> E[N];
vector<PII> e[N],re[N];
queue<int> q;

int find(int x) {
	return f[x]==x?x:f[x]=find(f[x]);
}

int main() {
	scanf("%d%d",&n,&m);
	rep(i,0,m) {
		int x,y,w;
		scanf("%d%d%d",&x,&y,&w);
		E[i]={w,x,y};
		e[x].pb(mp(y,w));
		re[y].pb(mp(x,w));
	}
	scanf("%d%d",&s,&l);
	rep(i,0,l) {
		int q;
		scanf("%d",&q);
		E[m++]={1<<30,q,n+1};
		e[q].pb(mp(n+1,0));
		re[n+1].pb(mp(q,0));
	}
	vs[s]=1;
	q.push(s);
	while (!q.empty()) {
		int u=q.front(); q.pop();
		for (auto [v,w]:e[u]) if (!vs[v]) {
			vs[v]=1;
			q.push(v);
		}
	}
	vt[n+1]=1;
	q.push(n+1);
	while (!q.empty()) {
		int u=q.front(); q.pop();
		for (auto [v,w]:re[u]) if (!vt[v]) {
			vt[v]=1;
			q.push(v);
		}
	}
	sort(E,E+m);
	reverse(E,E+m);
	rep(i,1,n+2) f[i]=i;
	ll ans=0;
	rep(i,0,m) {
		auto [w,u,v]=E[i];
		if (!vs[u]&&!vt[v]) continue;
		if (find(u)!=find(v)) {
			f[find(u)]=find(v);
		} else {
			ans+=w;
		}
	}
	printf("%lld\n",ans);
}