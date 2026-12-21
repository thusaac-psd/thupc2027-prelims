#include <stdio.h>
#include <iostream>
#include <time.h>
#include <vector>
#include <algorithm>
constexpr int N = 2000000;
int T, n, a[N + 5], d[N + 5];
struct edge
{
	int u, v;
	edge(int u, int v) : u(u), v(v) {}
};
std::vector<edge> es;
std::vector<int> g[N + 5];
long long b[N + 5];
int p1[N + 5], p2[N + 5]; // [k = 0]  p1  [k = 1]  p2  [k = 2]
long long query(int u, long long x)
{
	long long res = x + x - a[u];
	for (int v : g[u])
	{
		auto calc = [&x, &v, &u](long long i) -> long long
			{
				if (i < a[v])
					i = a[v];
				return (i <= p1[v] ? b[v] : i <= p2[v] ? b[v] + (i - p1[v]) : b[v] + (i << 1) - p2[v] - p1[v])
					- (i < x ? i : x) - (i < x + a[v] - a[u] ? i : x + a[v] - a[u]) + a[v];
			};
		res += std::min({ calc(0), calc(p1[v]), calc(p2[v]), calc(x), calc(x + a[v] - a[u]) });
	}
	return res;
}
void dfs(int u, int fa)
{
	if (fa)
		g[u].erase(std::find(g[u].begin(), g[u].end(), fa));
	for (int v : g[u])
		dfs(v, u);
	int l = std::max(a[u], 0), r = 2e9;
	while (l < r)
	{
		int mid = l + (r - l) / 3;
		if (query(u, mid + 1) - query(u, mid) <= 0)
			l = mid + 1;
		else
			r = mid;
	}
	b[u] = query(u, l);
	p1[u] = l;

	r = 1e9;
	while (l < r)
	{
		int mid = l + (r - l >> 1);
		if (query(u, mid + 1) - query(u, mid) <= 1)
			l = mid + 1;
		else
			r = mid;
	}
	p2[u] = l;
}
int main()
{
	// clock_t start = clock();
	// scanf("%d", &T);
	std::cin.tie(nullptr)->sync_with_stdio(false);
	std::cin >> T;
	while (~--T)
	{
		// scanf("%d", &n);
		std::cin >> n;
		for (int i = 1; i <= n; ++i)
			std::cin >> a[i];
		// scanf("%d", a + i);
		for (int i = 1, u, v; i < n; ++i)
		{
			// scanf("%d%d", &u, &v);
			std::cin >> u >> v;
			++d[u];
			++d[v];
			es.emplace_back(u, v);
		}
		for (int i = 1; i <= n; ++i)
			g[i].reserve(d[i]);
		for (auto [u, v] : es)
		{
			g[u].push_back(v);
			g[v].push_back(u);
		}

		dfs(1, 0);
		// printf("%lld\n", b[1]);
		std::cout << b[1] << '\n';

		for (int i = 1; i <= n; ++i)
		{
			g[i].clear();
			g[i].shrink_to_fit();
			d[i] = 0;
		}
		es.clear();
	}
	// fprintf(stderr, "%dms\n", int(double(clock() - start) / CLOCKS_PER_SEC * 1000));
	// std::cerr << int(double(clock() - start) / CLOCKS_PER_SEC * 1000) << '\n';
	return 0;
}