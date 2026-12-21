#include <stdio.h>
#include <vector>
#include <algorithm>
constexpr int N = 2000000;
int T, n, a[N + 5];
long long inc[N + 5], dec[N + 5];
std::vector<int> g[N + 5];
long long ans;
void release(int u)
{
	static std::vector<long long> vec;
	vec.clear();
	for (int v : g[u])
	{
		vec.push_back(inc[v]);
		vec.push_back(dec[v] + a[u]);
	}
	std::sort(vec.begin(), vec.end());
	long long need = vec.empty() ? 0LL : vec[vec.size() - 2];
	if (need > inc[u])
	{
		for (long long x : vec)
			ans -= std::max(0LL, std::min(x, need) - inc[u]);
		ans += (need - inc[u]) << 1;
		inc[u] = need;
		dec[u] = inc[u] - a[u];
	}
}
void pushup(int u, int fa)
{
	for (int v : g[u])
		if (v != fa)
			pushup(v, u);
	release(u);
}
void pushdown(int u, int fa)
{
	release(u);
	for (int v : g[u])
		if (v != fa)
			pushdown(v, u);
}
int main()
{
	scanf("%d", &T);
	while (~--T)
	{
		scanf("%d", &n);
		for (int i = 1; i <= n; ++i)
			scanf("%d", a + i);
		for (int i = 1, u, v; i < n; ++i)
		{
			scanf("%d%d", &u, &v);
			g[u].push_back(v);
			g[v].push_back(u);
		}

		ans = 0;
		for (int i = 1; i <= n; ++i)
		{
			inc[i] = std::max(a[i], 0);
			dec[i] = inc[i] - a[i];
			ans += inc[i] + dec[i];
		}
		for (int u = 1; u <= n; ++u)
			for (int v : g[u])
				if (u < v)
					ans -= std::min(inc[u], inc[v]) + std::min(dec[u], dec[v]);

		pushup(1, 0);
		pushdown(1, 0);
		printf("%lld\n", ans);

		for (int i = 1; i <= n; ++i)
			g[i].clear();
	}
	return 0;
}