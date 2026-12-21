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
维护并查集

若k<0
若sizeof S>=3则所有点权相等且其必须距离某个中心点的距离为-k/2
*/
ud t;
ud n;
ll k;
ll a[MAX];
vector<ud> e[MAX]; // 边
int d[MAX][MAX];   // 距离
ud fa[MAX];		   // 并查集代表元
ud sz[MAX];		   // 并查集大小
ull ans;
ll pp[MAX]; // 2的幂
ud ff(ud x)
{ // find father
	return fa[x] == x ? x : fa[x] = ff(fa[x]);
}
void gtr(ud x, ud y)
{ // 合并
	x = ff(x), y = ff(y);
	if (x == y)
		return;
	if (sz[x] < sz[y])
		swap(x, y);
	fa[y] = x;
	sz[x] += sz[y];
}
void dfs(ud s, ud u, int p, ud dep)
{
	d[s][u] = dep;
	for (auto v : e[u])
		if (v != p)
			dfs(s, v, u, dep + 1);
}
void sol(ud u, ud p, ud l)
{ // 处理k==0
	ud cnt = 0;
	for (auto v : e[u])
		if (v != p && a[v] == a[u] + 1)
		{
			cnt++;
			sol(v, u, l + 1);
		}

	if (cnt == 0) // 叶
		ans = (ans + pp[l - 1] - 1 + mod) % mod;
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
			fa[i] = i;
			sz[i] = 1;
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
			dfs(i, i, -1, 0); // 预处理d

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
			{
				ans++;
				ans %= mod;
				for (auto v : e[i])
					if (a[v] == a[i] + 1)
						sol(v, i, 2);
			}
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
				ll D = -k / 2;
				for (ud i = 1; i <= n; ++i)
				{
					unordered_map<ll, int> c;
					for (ud f = 1; f <= n; ++f)
						if (d[i][f] == D)
							++c[a[f]];
					for (auto &f : c)
					{
						ll m = f.second;
						if (m >= 3)
						{
							ll v = (mod + pp[m] - 1 - m - m * (m - 1) / 2) % mod;
							ans = (ans + v + mod) % mod;
						}
					}
				}
			}
		}
		cout << ans % mod << '\n';
	}
}