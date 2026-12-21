#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
int n, a[N], f[N], p[N], df[N], st[N];
vector<int> v[N];
void solve(){
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i], v[i].clear();
	for(int i = 1, x, y; i < n; i++){
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	int tp = 0;
	st[tp++] = 1;
	p[1] = 0;
	int os = 0;
	while(tp){
		int u = st[--tp];
		df[os++] = u;
		for(int x : v[u]){
			if(x != p[u]){
				p[x] = u;
				st[tp++] = x;
			}
		}
	}
	int ans = 0;
	for(int i = os - 1; i >= 0; i--){
		int u = df[i];
		int ps = 0, ns = 0;
		for(int x : v[u]){
			if(x != p[u]){
				if(f[x] > 0) ps += f[x];
				else ns -= f[x];
			}
		}
		int mn = min(ps, ns);
        ans += mn * 2;
        ps -= mn, ns -= mn;
        if(a[u] > 0) {
            ans += a[u];
            f[u] = max(ps - a[u], 0ll) - ns;
        } else {
            ans += -a[u];
            f[u] = ps - max(ns + a[u], 0ll);
        }
	}
	cout << ans + abs(f[1]) << endl;
}
signed main(){
	int T;
	cin >> T;
	while(T--) solve();
}