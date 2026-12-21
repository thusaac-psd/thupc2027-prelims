#include <bits/stdc++.h>
using namespace std;
#define int long long

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define debug(x) cout << #x << " = " << x << "\n";
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define ull unsigned long long
#define vall(v) v.begin(), v.end()
#define vsz(v) (int)v.size()
#define ll long long

bool MemoryST;

const int N=2e6+10;

int n,a[N];
vi e[N];
pii ps[N];

void upd(pii &x, int v) {
	if(v>x.fi)
		x.se=x.fi,x.fi=v;
	else
		x.se=max(x.se,v);
}

void dfs(int u, int fa) {
	int c=0;
	ps[u].fi=ps[u].se=max(0ll,-a[u]);
	for(auto v:e[u]) if(v!=fa) {
		dfs(v,u);
		upd(ps[u],ps[v].fi);
		upd(ps[u],ps[v].se);
	}
	if(a[u]>=a[fa]) ps[u].fi+=a[u]-a[fa];
	else ps[u].se+=a[u]-a[fa];
}

void Mainsolve() {
	int n;cin>>n;
	rep(i,1,n) cin>>a[i];
	rep(i,1,n) e[i].clear();
	rep(i,1,n-1) {
		int u,v;cin>>u>>v;
		e[u].pb(v); e[v].pb(u);
	}
	dfs(1,0);
	cout<<ps[1].fi+ps[1].se<<"\n";
}

bool MemoryED;
signed main() {
//	freopen (".in", "r", stdin);
//	freopen (".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

	cerr << fixed << setprecision(6) << (&MemoryST - &MemoryED) / 1024.0 / 1024.0 << "MB\n";

	int T = 1; cin >> T;
	while (T--) Mainsolve();

	cerr << endl << 1e3 * clock() / CLOCKS_PER_SEC << "ms\n";
	return 0;
}