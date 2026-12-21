#include <bits/stdc++.h>
#define int long long
using namespace std;

#define FOR(x, y, z) for(int (x) = (y); (x) <= (z); (x)++)
#define ROF(x, y, z) for(int (x) = (y); (x) >= (z); (x)--)
#define pb push_back
#define mp make_pair

const int N = 2e6 + 10;
int n, a[N], F[N], f[N];
vector<int> g[N];

void dfs(int u, int pre){
	int fir = 0, sec = 0, mx = 0;
	for(auto v : g[u]) if(v != pre){
		dfs(v, u);
		int vp = max(0ll, a[v]) - max(0ll, a[u]);
		int vn = max(0ll, -a[v]) - max(0ll, -a[u]);
		int now = max(vp, vn) + f[v];
		if(now >= fir) swap(fir, now);
		if(now >= sec) swap(sec, now);
		mx = max(mx, vp + vn + F[v]);
	}
	f[u] = fir, F[u] = max({fir, fir + sec, mx});
	return ;
}

void solve(){
	FOR(i, 0, n) a[i] = F[i] = f[i] = 0, g[i].clear();

	cin >> n;
	FOR(i, 1, n) cin >> a[i];
	FOR(i, 1, n - 1){
		int x, y; cin >> x >> y;
		g[x].pb(y), g[y].pb(x);
	}

	dfs(1, 0);
	cout << F[1] + abs(a[1]) << "\n";
	return ;
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);

	int T; cin >> T;
	while(T--) solve();
	return 0;
}