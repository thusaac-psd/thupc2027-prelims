#include<bits/stdc++.h>
using namespace std;
//#pragma optimize(2)
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define str string
#define db double
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pq priority_queue
#define pqMax(x) pq< x >
#define pqMin(x) pq< x ,vector< x >,greater< x > >
#define MP make_pair
#define pb push_back
#define all(x) (x).begin(),(x).end()
#define lowbit(x) ((x)&(-(x)))
#define sz(x) ((int) (x).size())
#define ms(a,t) memset(a,t,sizeof(a))
const ll INF = 0x3f3f3f3f;
const int maxn = 2e5+10;
const int maxm = 2e5+10;
const ll mod = 1e9+7;
const db eps = 1e-6;
//ll read() {
//	ll x=0,f=1;char ch=getchar();
//	while (ch<'0'||ch>'9'){if (ch=='-') f=-1;ch=getchar();}
//	while (ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}
//return x*f;
//}
int n,m;
ll a[maxn];
vector<int> G[maxn];
ll op[maxn][2],mx[maxn][2],rec[maxn][2];
ll val[maxn],mn[maxn];
void dfs(int x,int fa) {
	mx[x][0] = max(a[x],0ll); mx[x][1] = -INF;
	op[x][0] = 0; op[x][1] = -INF;
	val[x] = 0;
	for(int to : G[x]) if(to != fa){ 
		dfs(to,x);
		mx[x][1] = max(mx[x][1],val[to]);
		if(mx[x][1] > mx[x][0]) swap(mx[x][1],mx[x][0]);
		op[x][1] = max(op[x][1],val[to]-a[to]);
		if(op[x][1] > op[x][0]) swap(op[x][1],op[x][0]);
	}
	val[x] = max(mx[x][0],a[x]+op[x][0]);
	mn[x] = val[x];
	for(int to : G[x]) if(to != fa) {
		ll v1 = mx[x][0],v2 = op[x][0];
		if(v1 == val[to]) v1 = mx[x][1];
		if(v2 == val[to]-a[to]) v2 = op[x][1];
		v1 = max(v1,mn[to]); 
		mn[x] = min(mn[x],max(v1,a[x]+v2));
	}
	// 记录 mn 表示当可以舍弃一些操作后，val[x] 的最小值,那么首先他还得大于每个儿子
	// 而选择一个儿子也选择 mn，那么操作数和值的上界都减少了
}
ll ans;
void dfs1(int x,int fa) {
	if(fa) {
		mx[x][1] = max(mx[x][1],val[fa]);
		op[x][1] = max(op[x][1],val[fa]-a[fa]);
		if(mx[x][1] > mx[x][0]) swap(mx[x][1],mx[x][0]);
		if(op[x][1] > op[x][0]) swap(op[x][1],op[x][0]);
		val[x] = max(mx[x][0],a[x]+op[x][0]);
		mn[x] = val[x];
		for(int to : G[x]) if(to != fa) {
			ll v1 = mx[x][0],v2 = op[x][0];
			if(v1 == val[to]) v1 = mx[x][1];
			if(v2 == val[to]-a[to]) v2 = op[x][1];
			v1 = max(v1,mn[to]); 
			mn[x] = min(mn[x],max(v1,a[x]+v2));
		}
	}
//	cerr<<x<<' '<<val[x]<<' '<<mn[x]<<'\n';
	ans = min(ans,mn[x]+(mn[x]-a[x]));
	for(int to : G[x]) if(to != fa) {
		ll v1 = mx[x][0],v2 = op[x][0];
		if(v1 == val[to]) v1 = mx[x][1];
		if(v2 == val[to]-a[to]) v2 = op[x][1];
		val[x] = max(v1,a[x]+v2);
		dfs1(to,x);
	}
}
void Solve() {
	cin >> n;
	for(int i=1;i<=n;i++) {
		cin >> a[i];
	}
	for(int i=1,u,v;i<n;i++) {
		cin >> u >> v;
		G[u].pb(v); G[v].pb(u);
	}
	ans = INF*INF;
	for(int i = 1; i <= n; i++) {
		dfs(i,0);
		ans = min(ans,(val[i]-a[i])+mn[i]);
	}
	cout<<ans<<'\n';
	for(int i = 1; i <= n; i++) {
		G[i].clear();
	}
}
int main() {
//	freopen(".in","r",stdin); freopen(".out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int tt; cin >> tt ; while(tt--)
	Solve();
	return 0;
}