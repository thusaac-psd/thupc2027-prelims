#include<bits/stdc++.h>
#define M 2005
using namespace std;
const int mod = 1000000007;
int n, k, a[M], id[M], rk[M], dis[M][M], cnts, cntb, Ok;
vector<int> v[M];
void dfs(int x, int ft, int d, int rt)
{
	dis[rt][x] = d;
	for(auto t : v[x]) if(t != ft) dfs(t, x, d + 1, rt);
}
bool ok(int i, int j)
{
	return (abs(a[i] - a[j]) == dis[i][j] + Ok);
}
void dfs1(int x, int ft, int rt)
{
	if(dis[rt][x] <= k) return;
	// cout << "TO: " << x << ' ' << ft << ' ' << rt << '\n';
	for(auto t : v[x]) if(t != ft) dfs1(t, x, rt);
	cnts += (rk[x] < rk[rt] && ok(rt, x));
	// cout << dis[rt][x] << '\n';
	cntb += (rk[x] > rk[rt] && ok(rt, x));
}
void solve()
{
	cin >> n >> k;
	Ok = k;
	for(int i = 1; i <= n; i++) v[i].clear();
	for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
	for(int i = 1; i <= n; i++) cin >> a[i], id[i] = i;
	sort(id + 1, id + n + 1, [&](int x, int y){ return a[x] < a[y]; });
	for(int i = 1; i <= n; i++) rk[id[i]] = i;
	for(int i = 1; i <= n; i++) dfs(i, 0, 0, i);
	// for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) cout << i << ' ' << j << ' ' << dis[i][j] << '\n';
	int ans = n;
	for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) if(ok(i, j)) ans++;
	if(k <= 0 && (-k) % 2 == 0)
	{
		k = -k;
		k /= 2;
		// cout << k << '\n';
		for(int i = 1; i <= n; i++)
		{
			for(int j = 1; j <= n; j++) if(dis[i][j] == k)
			{
				int cs = (rk[j] < rk[i] && ok(i, j)), cb = (rk[j] > rk[i] && ok(i, j));
				for(auto t : v[j])
				{
					cnts = cntb = 0;
					dfs1(t, 0, i);
					// cout << i << ' ' << j << ' ' << t << ' ' << cnts << ' ' << cntb << '\n';
					(ans += cs * cntb + cb * cnts) %= mod;
					cs += cnts, cb += cntb;
				}
			}
		}
	}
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