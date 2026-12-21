#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
#define eb emplace_back
using namespace std;
using ll = long long;
constexpr int N{300005};
int n, m, s, k, a[N], fa[N];
ll ans;
vector<int> e[N], re[N];
bitset<N> v1, v2;
int f(int x)
{
	return x == fa[x] ? x : fa[x] = f(fa[x]);
}
void dfs(int u, vector<int>* e, bitset<N>& vis)
{
	if(vis[u])
		return;
	vis[u] = 1;
	for(int v : e[u])
		dfs(v, e, vis);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	vector<tuple<ll, ll, ll>> es(m);
	for(auto& [w, u, v] : es)
		cin >> u >> v >> w, e[u].eb(v), re[v].eb(u);
	cin >> s >> k;
	dfs(s, e, v1);
	rep(i, 1, n)
		fa[i] = i;
	rep(i, 1, k)
	{
		cin >> a[i];
		if(!v1[a[i]])
			--i, --k;
	}
	rep(i, 1, k)
		dfs(a[i], re, v2);
	rep(i, 2, k)
		fa[f(a[i])] = f(a[1]);
	sort(es.begin(), es.end(), greater<tuple<ll, ll, ll>>());
	for(auto [w, u, v] : es) if(v1[u] && v2[u] && v1[v] && v2[v])
	{
		ans += w;
		if(f(u) != f(v))
			fa[f(u)] = f(v), ans -= w;
	}
	cout << ans << "\n";
	return 0;
}