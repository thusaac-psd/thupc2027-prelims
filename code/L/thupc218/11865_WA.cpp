#include<bits/stdc++.h>
#define M 2005
#define int long long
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
unordered_map<int, vector<pair<int, int> > > mp;
int rt, f[8], g[8];
void dfs2(int x, int ft, int bel)
{
	if(!bel && x != rt) bel = x;
	if(dis[rt][x] == k) mp[a[x]].push_back({bel, 0});
	int ted = a[x] + dis[rt][x] + k * 2;
	if(a[x] < ted) mp[ted].push_back({bel, 1});
	ted = a[x] - dis[rt][x] - k * 2;
	// cout << x << ' ' << ted << '\n';
	if(a[x] > ted) mp[ted].push_back({bel, 2});
	// cout << x << ' ' << rt << ' ' << bel << '\n';
	for(auto t : v[x]) if(t != ft) dfs2(t, x, bel);
}
void add(int &x, int y)
{
	if((x += y) >= mod) x -= mod;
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
			rt = i;
			mp.clear();
			dfs2(i, 0, 0);
			for(auto t : mp)
			{
				unordered_map<int, array<int, 3> > mp1;
				for(auto t1 : t.second) mp1[t1.first][t1.second]++;// cout << t.first << ' ' << t1.first << ' ' << t1.second << '\n';
				memset(f, 0, sizeof(f));
				f[0] = 1;
				int c0 = 0, tot = 0, c1 = 0, c2 = 0;
				for(auto t1 : mp1)
				{
					memcpy(g, f, sizeof(g));
					for(int S = 0; S < 8; S++) for(int i : {0, 1, 2}) if(!(i && (S & (1 << i)))) add(g[S | (1 << i)], 1ll * f[S] * (t1.second)[i] % mod);
					memcpy(f, g, sizeof(f));
					add(tot, 1ll * (t1.second)[0] * c0 % mod);
					add(tot, 1ll * (t1.second)[0] * c1 % mod);
					add(tot, 1ll * (t1.second)[0] * c2 % mod);
					add(tot, 1ll * (t1.second)[1] * c0 % mod);
					add(tot, 1ll * (t1.second)[2] * c0 % mod);
					add(c0, (t1.second)[0]);
					add(c1, (t1.second)[1]);
					add(c2, (t1.second)[2]);
				}
				add(ans, mod - tot - c0);
				// cout << tot << '\n';
				for(int S = 0; S < 8; S++) if(S & 1) add(ans, f[S]);// cout << i << ' ' << t.first << ' ' << S << ' ' << f[S] << '\n';
			}
			// for(int j = 1; j <= n; j++) if(dis[i][j] == k)
			// {
				// int cs = (rk[j] < rk[i] && ok(i, j)), cb = (rk[j] > rk[i] && ok(i, j));
				// for(auto t : v[j])
				// {
					// cnts = cntb = 0;
					// dfs1(t, 0, i);
					// // cout << i << ' ' << j << ' ' << t << ' ' << cnts << ' ' << cntb << '\n';
					// (ans += cs * cntb + cb * cnts) %= mod;
					// cs += cnts, cb += cntb;
				// }
			// }
		}
	}
	cout << (ans % mod + mod) % mod << '\n';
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