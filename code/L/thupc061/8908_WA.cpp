#include <bits/stdc++.h>
#define ll long long
#define ud unsigned
#define ull ud ll
#define db double
#define fr(x)                      \
	freopen(#x ".in", "r", stdin); \
	freopen(#x ".out", "w", stdout)
using namespace std;
const ud MAX = 2.1e3;
const ull mod = 1e9 + 7;
/*
可能是点分治？
假设现已经找出分割点
两棵树分别被记录为两个map，遍历每个键值对以O(n)查找此映射的权值（？）
每个点都记录两遍（a[i]+dis(i,k) a[i]-dis(i,k) k为分割点）
总时间复杂度O(nlogn)
不对，为什么n<=2e3???
求和n^2=5*4e6=2e7

显然若k>0则
sizeof S=2
暴力枚举点对

若k==0则
只有可能是一条链上取一些点

若k<0
若sizeof S>=3则所有点权相等且其必须距离某个中心点的距离为-k/2
*/
ud t;
ud n;
ll k, D;
ll a[MAX];
vector<ud> e[MAX]; // 边
int d[MAX][MAX];   // 距离
ull ans;
ll pp[MAX]; // 2的幂
unordered_map<ll, unordered_map<int, int>> cnt;
void bt(ud s, ud u, int p, ud dep)
{
	d[s][u] = dep;
	for (auto v : e[u])
		if (v != p)
			bt(s, v, u, dep + 1);
}
ull sol(ud u, ud p, ud dep)
{
	ull res = (dep == 0) ? 1 : pp[dep - 1];
	for (auto &v : e[u])
		if (v != p && a[v] == a[u] - 1)
			res = (res + sol(v, u, dep + 1)) % mod;
	return res;
}
void dfs(ud u, ud p, ud dep, ud br)
{
	if (dep == D)
	{
		cnt[a[u]][br]++;
		return;
	}
	for (auto &i : e[u])
		if (i != p)
			dfs(i, u, dep + 1, br);
}
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	pp[0] = 1;
	for (ud i = 1; i < MAX; ++i)
		pp[i] = (pp[i - 1] << 1) % mod; // 初始化2的整数次幂
	cin >> t;
	while (t--)
	{
		cin >> n >> k;
		for (ud i = 1; i <= n; ++i)
		{ // 初始化
			e[i].clear();
		}

		for (ud i = 1; i < n; ++i)
		{ // 输入
			ud u, v;
			cin >> u >> v;
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		for (ud i = 1; i <= n; ++i)
			cin >> a[i]; // 输入
		for (ud i = 1; i <= n; ++i)
			bt(i, i, -1, 0); // 预处理d

		ans = 0;
		if (k > 0)
		{ // 暴力枚举
			ans = n;
			for (ud i = 1; i <= n; ++i)
				for (ud f = i + 1; f <= n; ++f)
					if (abs(a[i] - a[f]) == d[i][f] + k)
						ans++;
		}
		else if (k == 0)
		{ // 枚举起点
			for (ud i = 1; i <= n; ++i)
				ans = (ans + sol(i, 0,0)) % mod;
		}
		else
		{ // 围绕一个中心点
			ans = n;
			for (ud i = 1; i <= n; ++i)
				for (ud f = i + 1; f <= n; ++f)
					if (abs(a[i] - a[f]) == d[i][f] + k)
						ans++; // n^2<=4e6

			if (!((-k) & 1))
			{
				D = -k / 2;
				for (ud i = 1; i <= n; ++i)
				{
					cnt.clear();
					for (auto &v : e[i])
						dfs(v, i, 1, v);

					for (auto &f : cnt)
					{
						auto &br = f.second;
						ll m = 0, tt = 1, ts = 0, sc = 0;

						for (auto &bt : br)
						{
							ll ci = bt.second;
							m += ci;
							tt = (tt * (1 + ci)) % mod;
							ts = (ts + sc * ci) % mod;
							sc = (sc + ci) % mod;
						}

						if (m >= 3)
						{
							ans = (ans + tt - 1 - m - ts + mod) % mod;
						}
					}
				}
			}
		}
		cout << ans % mod << '\n';
	}
}