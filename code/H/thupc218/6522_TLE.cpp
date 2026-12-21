#include<bits/stdc++.h>
#define M 2000005
#define int long long
using namespace std;
const int inf = 0x3f3f3f3f3f3f3f3f;
int n, a[M], X[M], Y[M], L[M], R[M], tot, rk[M];
vector<int> v[M];
pair<int, int> calc(vector<pair<int, int> > seq, int x)
{
	int bsx, bsy;
	if(x >= 0) bsx = 0, bsy = x;
	else bsx = -x, bsy = 0;
	int mx0 = -inf, mx1 = -inf;
	auto Ins = [&](int x)
	{
		if(x >= mx1) mx0 = mx1, mx1 = x;
		else mx0 = max(mx0, x);
	};
	for(auto t : seq)
	{
		if(x >= 0) Ins(t.first), Ins(t.second - x);
		else Ins(t.first - (-x)), Ins(t.second);
	}
	if(x >= 0) bsx = max(bsx, mx0), bsy = max(bsy, mx0 + x);
	else bsx = max(bsx, mx0 + (-x)), bsy = max(bsy, mx0);
	return {bsx, bsy};
}
// void dfs(int x, int ft)
// {
	// vector<pair<int, int> > seq;
	// for(auto t : v[x]) if(t != ft) dfs(t, x), seq.push_back({X[t], Y[t]});
	// pair<int, int> res = calc(seq, a[x]);
	// X[x] = res.first, Y[x] = res.second;
// }
// void dfs1(int x, int ft)
// {
	// vector<pair<int, int> > seq;
	// for(auto t : v[x]) seq.push_back({X[t], Y[t]});
	// pair<int, int> res = calc(seq, a[x]);
	// X[x] = res.first, Y[x] = res.second;
	// for(auto t : v[x]) if(t != ft) dfs1(t, x);
// }
void dfs2(int x, int ft)
{
	L[x] = ++tot;
	rk[tot] = x;
	for(auto t : v[x]) if(t != ft) dfs2(t, x);
	R[x] = tot;
}
void Mk(int x, vector<pair<int, int> > &seq)
{
	pair<int, int> res = calc(seq, a[x]);
	X[x] = res.first, Y[x] = res.second;
}
void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i], v[i].clear();
	for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
	dfs2(1, 0);
	tot = 0;
	vector<pair<int, int> > seq;
	for(int i = 1; i <= n; i++) Mk(i, seq);
	for(int _ = 1; _ <= 20; _++)
	{
		for(int i = 1; i <= n; i++)
		{
			vector<pair<int, int> > Seq;
			int x = rk[i];
			for(auto t : v[x]) Seq.push_back({X[t], Y[t]});
			Mk(x, Seq);
		}
		for(int i = n; i >= 1; i--)
		{
			vector<pair<int, int> > Seq;
			int x = rk[i];
			for(auto t : v[x]) Seq.push_back({X[t], Y[t]});
			Mk(x, Seq);
		}
	}
	// dfs(1, 0);
	// dfs1(1, 0);
	__int128 ans = 0;
	for(int i = 1; i <= n; i++) ans += X[i] + Y[i];// cout << X[i] << ' ' << Y[i] << '\n';
	for(int i = 1; i <= n; i++) for(auto t : v[i]) if(t > i) ans -= min(X[i], X[t]), ans -= min(Y[i], Y[t]);
	cout << (int)ans << '\n';
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}