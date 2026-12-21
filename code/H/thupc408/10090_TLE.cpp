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
const int maxn = 2e6+10;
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
ll op[maxn][3],mx[maxn][3];
ll val[maxn],mn[maxn];
void dfs(int x,int fa) {
	mx[x][0] = max(a[x],0ll); mx[x][1] = -INF; mx[x][2] = -INF;
	op[x][0] = max(-a[x],0ll); op[x][1] = 0; op[x][2] = 0;
	for(int to : G[x]) if(to != fa){ 
		dfs(to,x);
		mx[x][2] = max(mx[x][2],val[to]);
		if(mx[x][2] > mx[x][1]) swap(mx[x][2],mx[x][1]);
		if(mx[x][1] > mx[x][0]) swap(mx[x][1],mx[x][0]);
		op[x][2] = max(op[x][2],val[to]-a[to]);
		if(op[x][2] > op[x][1]) swap(op[x][2],op[x][1]);
		if(op[x][1] > op[x][0]) swap(op[x][1],op[x][0]);
	}
	val[x] = max(mx[x][0],a[x]+op[x][0]);
	mn[x] = val[x];
	for(int to : G[x]) if(to != fa) {
		ll v1 = mx[x][0],v2 = op[x][0];
		if(v1 == val[to]) v1 = mx[x][1];
		if(v2 == val[to]-a[to]) v2 = op[x][1];
		v1 = max(v1,mn[to]); 
	//	v2 = max(v2,mn[to]-a[to]);
		mn[x] = min(mn[x],max(v1,a[x]+v2));
	}
	// 记录 mn 表示当可以舍弃一些操作后，val[x] 的最小值,那么首先他还得大于每个儿子
	// 而选择一个儿子也选择 mn，那么操作数和值的上界都减少了
}
ll ans;
void dfs1(int x,int fa) {
	if(fa) {
//		dfs(fa,x); // ?????
		mx[x][0] = max(a[x],0ll); mx[x][1] = -INF; mx[x][2] = -INF;
		op[x][0] = max(-a[x],0ll); op[x][1] = 0; op[x][2] = 0;
		for(int to : G[x]) { 
			mx[x][2] = max(mx[x][2],val[to]);
			if(mx[x][2] > mx[x][1]) swap(mx[x][2],mx[x][1]);
			if(mx[x][1] > mx[x][0]) swap(mx[x][1],mx[x][0]);
			op[x][2] = max(op[x][2],val[to]-a[to]);
			if(op[x][2] > op[x][1]) swap(op[x][2],op[x][1]);
			if(op[x][1] > op[x][0]) swap(op[x][1],op[x][0]);
		}
		val[x] = max(mx[x][0],a[x]+op[x][0]);
		mn[x] = val[x];
		for(int to : G[x]) {
			ll v1 = mx[x][0],v2 = op[x][0];
			if(v1 == val[to]) v1 = mx[x][1];
			if(v2 == val[to]-a[to]) v2 = op[x][1];
			v1 = max(v1,mn[to]); 
		//	v2 = max(v2,mn[to]-a[to]);
			mn[x] = min(mn[x],max(v1,a[x]+v2));
		}
	}
//	cerr<<x<<' '<<val[x]<<' '<<mn[x]<<' '<<val[fa]<<' '<<mn[fa]<<'\n';
	ans = min(ans,val[x]+(mn[x]-a[x]));
	ll u1 = mn[x],u2 = val[x];
	for(int to : G[x]) if(to != fa) {
//		if(val[to] > mx[x][2] || val[to]-a[to] > op[x][2]) {
		vector<ll> t1(3,0),t2(3,0);
		if(true) {
			t1[0] = max(a[x],0ll); t1[1] = -INF; t1[2] = -INF;
			t2[0] = max(-a[x],0ll); t2[1] = 0; t2[2] = 0;
			for(int to2 : G[x]) if(to2 != to) {
				t1[2] = max(t1[2],val[to2]);
				if(t1[2] > t1[1]) swap(t1[2],t1[1]);
				if(t1[1] > t1[0]) swap(t1[1],t1[0]);
				t2[2] = max(t2[2],val[to2]-a[to2]);
				if(t2[2] > t2[1]) swap(t2[2],t2[1]);
				if(t2[1] > t2[0]) swap(t2[1],t2[0]);
//				cerr<<"  "<<to2<<' '<<val[to2]<<'\n';
			}
			val[x] = max(t1[0],a[x]+t2[0]);
//			cerr<<' '<<x<<' '<<to<<' '<<val[x]<<' '<<t1[0]<<' '<<t2[0]<<' '<<mn[x]<<'\n';
			mn[x] = val[x];
			for(int to2 : G[x]) if(to2 != to) {
				ll v1 = t1[0],v2 = t2[0];
				if(v1 == val[to2]) v1 = t1[1];
				if(v2 == val[to2]-a[to2]) v2 = t2[1];
				v1 = max(v1,mn[to2]); 
	//			v2 = max(v2,mn[to2]-a[to2]);
				mn[x] = min(mn[x],max(v1,a[x]+v2));
			}
			dfs1(to,x);
//			for(int i = 0; i < 3; i++) swap(mx[x][i],t1[i]),swa(mx);
		} else {
			mn[x] = u1;
			val[x] = u2;
			dfs1(to,x);
		}
	}
	if(fa) {
		mx[x][0] = max(a[x],0ll); mx[x][1] = -INF; mx[x][2] = -INF;
		op[x][0] = max(-a[x],0ll); op[x][1] = 0; op[x][2] = 0;
		for(int to : G[x]) if(to != fa) { 
			mx[x][2] = max(mx[x][2],val[to]);
			if(mx[x][2] > mx[x][1]) swap(mx[x][2],mx[x][1]);
			if(mx[x][1] > mx[x][0]) swap(mx[x][1],mx[x][0]);
			op[x][2] = max(op[x][2],val[to]-a[to]);
			if(op[x][2] > op[x][1]) swap(op[x][2],op[x][1]);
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
	dfs(1,0);
	dfs1(1,0);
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