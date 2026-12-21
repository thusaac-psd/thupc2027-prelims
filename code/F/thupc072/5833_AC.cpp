#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
#define eb emplace_back
using namespace std;
using ll = long long;
constexpr int N{200005};
ll T, n, a[N], R[65][65];
vector<int> vs[65][65];
vector<vector<int>> ans;
bool chk(ll x)
{
	assert(x);
	for(; x % 2 == 0; x /= 2);
	for(; x % 3 == 0; x /= 3);
	return x == 1;
}
bool chk()
{
	if(n == 1)
	{
		return 1;
	}
	ll s = 0, c2 = 0, c3 = 0;
	rep(i, 1, n)
		s += a[i];
	rep(i, 1, n) if(s % a[i] != 0)
		return 0;
	auto get = [&](ll x, int i)
	{
		c2 = c3 = 0;
		for(; x % 2 == 0; x /= 2)
			++c2;
		for(; x % 3 == 0; x /= 3)
			++c3;
		vs[c2][c3].eb(i);
		return x == 1;
	};
	if(get(s, 0)) rep(i, 0, c2) rep(j, 0, c3)
		vs[i][j].clear(), R[i][j] = 0;
	else
		return 0;
	ll C2 = c2, C3 = c3;
	rep(i, 1, n) if(!get(a[i], i))
		return 0;
	// auto dfs = [&](int i, int j, ll need, auto&& con)
	// {
		// con(j - 1, con);
	// }
	ans.clear();
	auto add = [&](int i, int j, const vector<int>& v, int k, int cnt)
	{
		vector<int> t;
		int mn = v[k];
		rep(i, 0, cnt - 1)
			t.eb(v[k + i]), mn = min(mn, v[k + i]);
		ans.eb(t);
		vs[i][j].eb(mn);
	};
	auto to = [&](int i, int j, ll cnt)
	{
		// assert((ll)vs[i][j].size()>=cnt);
		// assert((vs[i][j].size()-cnt)%2==0);
		if(i == C2 && j == C3)
			return;
		if(i == C2)
			cnt = vs[i][j].size();
		if(j == C3)
			cnt = 0;
		// assert(cnt%3==0);
		rep(k, 0, cnt - 1) if(k % 3 == 0)
			add(i, j + 1, vs[i][j], k, 3);
		rep(k, cnt, vs[i][j].size() - 1) if((k - cnt) % 2 == 0)
			add(i + 1, j, vs[i][j], k, 2);
	};
	rep(i, 0, C2)
	{
		ll nd = i == C2;
		per(j, C3, 0)
		{
			R[i][j] = nd;
			if((ll)vs[i][j].size() < nd)
				nd = (nd - vs[i][j].size()) * 3;
			else
				nd = ((vs[i][j].size() - nd) & 1) * 3;
		}
		if(nd)
			return 0;//cout<<i<<endl;
		rep(j, 0, C3)
			to(i, j, R[i][j]);
		// rep(j,0,C3)cout<<vs[i+1][j].size()<<" \n"[j==C3];
	}
	// assert(!vs[C2][C3].empty());
	return 1;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	for(cin >> T; T--;)
	{
		cin >> n;
		rep(i, 1, n)
			cin >> a[i];
		ll d = a[1];
		rep(i, 2, n)
			d = __gcd(d, a[i]);
		rep(i, 1, n)
			a[i] /= d;
		if(!chk())
			cout << "No\n";
		else
		{
			cout << "Yes\n" << ans.size() << "\n";
			for(const auto& t : ans)
			{
				cout << t.size() << " ";
				for(int x : t)
					cout << x << " ";
				cout << "\n";
			}
		}
	}
	return 0;
}