#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
using namespace std;
using ll = long long;
constexpr int N{300005};
int n, m, s, k, a[N], fa[N];
ll ans;
int f(int x)
{
	return x == fa[x] ? x : fa[x] = f(fa[x]);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	vector<tuple<ll, ll, ll>> es(m);
	for(auto& [w, u, v] : es)
		cin >> u >> v >> w, ans += w;
	cin >> s >> k;
	rep(i, 1, n)
		fa[i] = i;
	rep(i, 1, k)
	{
		cin >> a[i];
		if(i > 1)
			fa[f(a[i])] = f(a[i - 1]);
	}
	sort(es.begin(), es.end(), greater<tuple<ll, ll, ll>>());
	for(auto [w, u, v] : es)
	{
		if(f(u) != f(v))
			fa[f(u)] = f(v), ans -= w;
	}
	cout << ans << "\n";
	return 0;
}