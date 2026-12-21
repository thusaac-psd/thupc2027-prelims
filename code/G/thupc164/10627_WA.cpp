#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int N = 3e5 + 5;

int n, m;
array<vector<pair<int, int>>, N> G, RG, G2;

array<bool, N> f1, f2;
int s, l;
array<int, N> c, qe, ers, ct;
ll ans;

class Union_Find
{
public:
array<int, N> gt;
	array<int, N> fa;
	inline int find(int u)
	{
		return (fa[u] == u ? u : fa[u] = find(fa[u]));
	}
	inline void merge(int u, int v)
	{
		u = find(u), v = find(v);
		gt[v] |= gt[u];
		fa[u] = v;
	}
	inline void Init()
	{
		for (int i = 0; i < N; i++) fa[i] = i;
	}
}uf;

int main()
{
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= m; i++)
	{
		int u, v, w;
		cin >> u >> v >> w;
		G[u].emplace_back(v, w);
		RG[v].emplace_back(u, w);
		G2[u].emplace_back(v, w);
		G2[v].emplace_back(u, w);
		ans += w;
	}
	cin >> s >> l;
	for (int i = 1; i <= l; i++)
	{
		cin >> qe[i];
		ct[qe[i]] = 1;
	}
	queue<int> q;
	q.emplace(s);
	f1[s] = 1;
	while (q.size())
	{
		int u = q.front();
		q.pop();
		f1[u] = 1;
		for (auto &[j, w] : G[u])
		{
			if (!f1[j]) f1[j] = 1, q.emplace(j);
		}
	}
	for (int i = 1; i <= l; i++) q.emplace(qe[i]), f2[qe[i]] = 1;
	while (q.size())
	{
		int u = q.front();
		q.pop();
		f2[u] = 1;
		for (auto &[j, w] : RG[u])
		{
			if (!f2[j]) f2[j] = 1, q.emplace(j);
		}
	}
	set<pair<int, int>> st;
	for (int i = 1; i <= n; i++)
	{
		if (!(f1[i] && f2[i]))
		{
			ers[i] = 1;
			for (auto &[j, w] : G2[i])
			{
				if (!st.count(minmax(i, j)))
				{
					st.emplace(minmax(i, j));
					ans -= w;
				}
			}
		}
	}
	uf.Init();
	vector<tuple<int, int, int>> egs;
	for (int i = 1; i <= l; i++) uf.gt[qe[i]] = qe[i];
	for (int i = 1; i <= n; i++)
	{
		for (auto &[j, w] : G[i])
		{
			if (!ers[i] && !ers[j])
			{
				egs.emplace_back(w, i, j);
			}
		}
	}
	sort(egs.begin(), egs.end(), greater<tuple<int, int, int>>());
	for (auto &[w, i, j] : egs)
	{
		if (uf.find(i) != uf.find(j) && (uf.gt[uf.find(i)] == uf.gt[uf.find(j)] || (!uf.gt[uf.find(i)]) || (!uf.gt[uf.find(j)])))
		{
			ans -= w;
			uf.merge(i, j);
		}
	}
	cout << ans << "\n";
	return 0;
}