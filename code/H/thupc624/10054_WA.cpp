#include<iostream>
#include<vector>
using namespace std;
typedef long long ll;
const int maxn = 2e6 + 5;
int T, n;
ll a[maxn], b[maxn], ans;
vector <int> e[maxn];
ll ab(ll x){ return x < 0 ? -x : x; }
void dfs(int x, int pa){
	ll mx = 0, mn = 0, mx2 = 0, mn2 = 0, c1, c2;
	a[x] = b[x] - b[pa];
	for(int i : e[x])
		if(i != pa){
			dfs(i, x);
			if(a[i] > 0){
				if(a[i] <= a[x]) continue;
				if(a[i] > mx) mx2 = mx, mx = a[i];
				else if(a[i] > mx2) mx2 = a[i];
			} else {
				if(a[i] >= a[x]) continue;
				if(a[i] < mn) mn2 = mn, mn = a[i];
				else if(a[i] < mn2) mn2 = a[i];
			}
		}
	ans += mx2 - mn2;
	a[x] += mx2 + mn2;
	mx -= mx2, mn -= mn2;
	if(a[x] + mx < 0) c1 = min(mn, a[x] + mx);
	else c1 = a[x] + mx + mn;
	if(a[x] + mn > 0) c2 = max(mx, a[x] + mn);
	else c2 = a[x] + mx + mn;
//	cout << "a: " << a[x] << ' ' << mx << ' ' << mn << ' ' << mx + min(ab(a[x] + mx), -mn) << ' ' << -mn + min(ab(a[x] + mn), mx) << ' ' << c1 << ' ' << c2 << '\n';
	if(mx + min(ab(a[x] + mx), -mn) < -mn + min(ab(a[x] + mn), mx) || (mx + min(ab(a[x] + mx), -mn) == -mn + min(ab(a[x] + mn), mx) && ab(c1) < ab(c2))){
		ans += mx + min(ab(a[x] + mx), -mn);
		if(a[x] + mx < 0) a[x] = min(mn, a[x] + mx);
		else a[x] += mx + mn;
	} else {
		ans += -mn + min(ab(a[x] + mn), mx);
		if(a[x] + mn > 0) a[x] = max(mx, a[x] + mn);
		else a[x] += mx + mn;
	}
//	cout << "x: " << x << ' ' << mx << ' ' << mn << ' ' << a[x] << ' ' << ans << '\n';
}
void solve(){
	ans = 0;
	cin >> n;
	for(int i = 1; i <= n; ++i) cin >> b[i], e[i].clear();
	for(int i = 1, u, v; i < n; ++i) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
	dfs(1, 0);
	cout << ans + ab(a[1]) << '\n';
}
int main(){
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
//	freopen("in.txt", "r", stdin);
//	freopen("on.txt", "w", stdout);
	cin >> T;
	for(; T; --T) solve();
	return 0;
}
/*
1
5
1 -4 -2 2 -5 
2 1
3 2
4 1
5 3
*/