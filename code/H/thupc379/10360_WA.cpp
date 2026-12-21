#include <bits/stdc++.h>
namespace xuan_never {
using namespace std;
// #define int long long
typedef long long ll;
#define fi first
#define se second
#define b_s basic_string
const int maxn(2e6 + 6);
int n;
ll a[maxn];
b_s<int> G[maxn];
ll op0[maxn], op1[maxn];
ll ans;
void dfs(int u, int fa) {
	b_s<ll> tmp;
	for (int v : G[u]) if (v ^ fa) {
		dfs(v, u);
		tmp += op0[v] - max(a[u], 0ll),
		tmp += op1[v] - max(-a[u], 0ll);
	}
	op0[u] = max(a[u], 0ll),
	op1[u] = max(-a[u], 0ll);
	if (tmp.size() >= 2) {
		nth_element(tmp.begin(), tmp.begin() + 1, tmp.end(), greater<ll>());
		// cerr << u << ": ";
		// for (ll v : tmp) cerr << v << ' '; cerr << '\n';
		tmp[1] = max(tmp[1], 0ll);
		op0[u] += tmp[1], op1[u] += tmp[1];
	}
	ans += op0[u] + op1[u];
	for (int v : G[u]) if (v ^ fa)
		ans -= min(op0[u], op0[v]) + min(op1[u], op1[v]);
}
void init() {
	for (int i = 1; i <= n; ++i)
		G[i].clear();
	ans = 0;
}
void mian() {
	init();
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	for (int i = 1, u, v; i < n; ++i)
		cin >> u >> v,
		G[u] += v, G[v] += u;
	if (n == 1) {
		cout << abs(a[1]) << '\n';
		return;
	}
	dfs(1, 0);
	// for (int i = 1; i <= n; ++i)
		// cerr << op0[i] << ' ' << op1[i] << '\n';
	cout << ans << '\n';
}
#undef int
} using namespace xuan_never;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false), cout.tie(nullptr);
//	init();
	int T = 1;
	cin >> T;
	while (T--) mian();
	return 0;
}
