#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 2008;
constexpr ll mod = 1e9+7;
int n,k,u,v,a[N],d[N];
ll POW2[N];
vector<int> to[N];
bitset<N> e[N],vst;
pair<int, int> pr[N];
void dfs(int u, int fa)
{
	d[u] = d[fa] + 1;
	for (auto v : to[u]) if (v != fa) dfs(v, u);
}
void mian()
{
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) e[i].reset(j);
	for (int u = 1; u <= n; ++u) to[u].clear();
	cin >> n >> k;
	for (int i = 1; i < n; ++i)
	{
		cin >> u >> v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	for (int u = 1; u <= n; ++u) cin >> a[u];
	for (int u = 1; u <= n; ++u)
	{
		dfs(u, 0);
		for (int v = 1; v <= n; ++v) if (d[v] - 1 + k == abs(a[u] - a[v])) e[u].set(v);
	}
	for (int u = 1; u <= n; ++u) pr[u] = make_pair(a[u], u);
	sort(pr + 1, pr + n + 1);
	POW2[0] = 1;
	for (int i = 1; i <= n; ++i) POW2[i] = (POW2[i - 1] << 1) % mod;
	ll ans = n;
	for (int l = 1; l < n; ++l)
	{
		int u = pr[l].second;
		for (int r = l + 1; r <= n; ++r)
		{
			int v = pr[r].second,k = (e[u] & e[v] & vst).count();
			if (e[u].test(v)) (ans += POW2[k]) %= mod;
			vst.set(v);
		}
		for (int i = 1; i <= n; ++i) vst.reset(i);
	}
	cout << ans << '\n';
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int t;
	cin >> t;
	while (t--) mian();
	return 0;
}