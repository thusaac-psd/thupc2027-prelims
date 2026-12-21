#include <stdio.h>
#include <vector>
#include <algorithm>
constexpr int N = 2000000;
int T, n, a[N + 5], inc[N + 5], dec[N + 5];
std::vector<int> g[N + 5];
long long ans;
void dfs(int u, int fa)
{
	if (fa)
		g[u].erase(std::find(g[u].begin(), g[u].end(), fa));
	for (int v : g[u])
		dfs(v, u);
	static std::vector<int> vec;
	vec.clear();
	for (int v : g[u])
	{
		vec.push_back(inc[v]);
		vec.push_back(dec[v] + a[u]);
	}
	std::sort(vec.begin(), vec.end());
	inc[u] = vec.empty() ? std::max(a[u], 0) : std::max(std::max(a[u], 0), vec[vec.size() - 2]);
	dec[u] = inc[u] - a[u];

	ans += inc[u] + dec[u];
	for (int v : g[u])
		ans -= std::min(inc[u], inc[v]) + std::min(dec[u], dec[v]);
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
		dfs(1, 0);
		printf("%lld\n", ans);

		ans = 0;
		for (int i = 1; i <= n; ++i)
			g[i].clear();
	}
	return 0;
}