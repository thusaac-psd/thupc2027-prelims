#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXN = 2e6 + 10;
int n;
ll a[MAXN], ans;
vector<int> eg[MAXN];

void dfs(int u, int fa) {
    for(int v : eg[u]) {
        if(v == fa) continue;
        ll bv = max(0ll, a[v]), bp = max(0ll, a[u]); 
        ll cv = max(0ll, -a[v]), cp = max(0ll, -a[u]);
        if(bv > bp) ans += bv - bp;
        if(cv > cp) ans += cv - cp;
        dfs(v, u);
    }
}

void solve(){
	cin >> n;
	for(int i = 1; i <= n; ++i) cin >> a[i], eg[i].clear();
	for(int i = 1; i <= n - 1; ++i) {
		int u, v; cin >> u >> v;
		eg[u].push_back(v), eg[v].push_back(u);
	}
	ans = abs(a[1]);
	dfs(1, 0);
	cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();

    return 0;
}