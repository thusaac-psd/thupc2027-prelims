#include<bits/stdc++.h>
#define M 2000005
#define int long long
using namespace std;
int n, a[M], X[M], Y[M];
vector<int> v[M];
pair<int, int> calc(vector<pair<int, int> > seq, int x)
{
	int bsx, bsy;
	if(x >= 0) bsx = 0, bsy = x;
	else bsx = -x, bsy = 0;
	vector<int> Seq;
	for(auto t : seq)
	{
		if(x >= 0) Seq.push_back(t.first), Seq.push_back(t.second - x);
		else Seq.push_back(t.first - (-x)), Seq.push_back(t.second);
	}
	sort(Seq.begin(), Seq.end());
	if(Seq.size() >= 2)
	{
		if(x >= 0) bsx = max(bsx, Seq[Seq.size() - 2]), bsy = max(bsy, Seq[Seq.size() - 2] + x);
		else bsx = max(bsx, Seq[Seq.size() - 2] + (-x)), bsy = max(bsy, Seq[Seq.size() - 2]);
	}
	return {bsx, bsy};
}
void dfs(int x, int ft)
{
	vector<pair<int, int> > seq;
	for(auto t : v[x]) if(t != ft) dfs(t, x), seq.push_back({X[t], Y[t]});
	pair<int, int> res = calc(seq, a[x]);
	X[x] = res.first, Y[x] = res.second;
}
void dfs1(int x, int ft)
{
	vector<pair<int, int> > seq;
	for(auto t : v[x]) seq.push_back({X[t], Y[t]});
	pair<int, int> res = calc(seq, a[x]);
	X[x] = res.first, Y[x] = res.second;
	for(auto t : v[x]) if(t != ft) dfs1(t, x);
}
void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i], v[i].clear();
	for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
	dfs(1, 0);
	dfs1(1, 0);
	int ans = 0;
	for(int i = 1; i <= n; i++) ans += X[i] + Y[i];// cout << X[i] << ' ' << Y[i] << '\n';
	for(int i = 1; i <= n; i++) for(auto t : v[i]) if(t > i) ans -= min(X[i], X[t]), ans -= min(Y[i], Y[t]);
	cout << ans << '\n';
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