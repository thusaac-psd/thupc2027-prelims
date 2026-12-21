#include<bits/stdc++.h>
using namespace std;
/*
dsu from Atcoder Library
*/

#include <algorithm>
#include <cassert>
#include <vector>

// Implement (union by size) + (path compression)
// Reference:
// Zvi Galil and Giuseppe F. Italiano,
// Data structures and algorithms for disjoint set union problems
struct dsu
{
public:
	dsu() : _n(0) {}
	explicit dsu(int n) : _n(n), parent_or_size(n, -1) {}
	
	int merge(int a, int b)
	{
		assert(0 <= a && a < _n);
		assert(0 <= b && b < _n);
		int x = leader(a), y = leader(b);
		if (x == y) return x;
		if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
		parent_or_size[x] += parent_or_size[y];
		parent_or_size[y] = x;
		return x;
	}
	
	bool same(int a, int b)
	{
		assert(0 <= a && a < _n);
		assert(0 <= b && b < _n);
		return leader(a) == leader(b);
	}
	
	int leader(int a)
	{
		assert(0 <= a && a < _n);
		return _leader(a);
	}
	
	int size(int a)
	{
		assert(0 <= a && a < _n);
		return -parent_or_size[leader(a)];
	}
	
	std::vector<std::vector<int>> groups()
	{
		std::vector<int> leader_buf(_n), group_size(_n);
		for (int i = 0; i < _n; i++)
		{
			leader_buf[i] = leader(i);
			group_size[leader_buf[i]]++;
		}
		std::vector<std::vector<int>> result(_n);
		for (int i = 0; i < _n; i++)
		{
			result[i].reserve(group_size[i]);
		}
		for (int i = 0; i < _n; i++)
		{
			result[leader_buf[i]].push_back(i);
		}
		result.erase(
		    std::remove_if(result.begin(), result.end(),
		                   [&](const std::vector<int> & v)
		{
			return v.empty();
		}),
		result.end());
		return result;
	}
	
private:
	int _n;
	// root node: -1 * component size
	// otherwise: parent
	std::vector<int> parent_or_size;
	
	int _leader(int a)
	{
		if (parent_or_size[a] < 0) return a;
		return parent_or_size[a] = _leader(parent_or_size[a]);
	}
};

uint64_t se(uint32_t s, uint32_t e)
{
	return ((uint64_t)s) << 32ll | ((uint64_t)e);
}
uint32_t ses(uint64_t  sese)
{
	return (uint32_t)(sese >> 32l);
}
uint32_t see(uint64_t  sese)
{
	return (uint32_t)(sese & (0xFFFFFFFF));
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
	uint32_t n, m;
	cin >> n >> m;
	unordered_map<uint64_t, uint64_t> cost;
	vector<vector<uint32_t>> toe(n + 1), tos(n + 1);
	
	{
		uint32_t x, y;
		uint64_t w;
		for (uint32_t i = 0; i < m; i++)
		{
			cin >> x >> y >> w;
			cost[se(x, y)] = w;
			toe[x].push_back(y);
			tos[y].push_back(x);
		}
	}
	
	uint32_t s, l;
	cin >> s >> l;
	
	cost[se(0, s)] = 0;
	toe[0].push_back(s);
	tos[s].push_back(0);
	
	vector<uint32_t> q(l);
	for (uint32_t i = 0; i < l; i++)
	{
		cin >> q[i];
		cost[se(q[i], 0)] = 2e9;
		toe[q[i]].push_back(0);
		tos[0].push_back(q[i]);
	}
	
	queue<uint32_t> sq;
	unordered_set<uint32_t> sus;
	sq.push(0);
	sus.insert(0);
	while (!sq.empty())
	{
		uint32_t t = sq.front();
		sq.pop();
		for (auto i : toe[t])
		{
			if (sus.count(i) == 0)
			{
				sus.insert(i);
				sq.push(i);
			}
		}
	}
	
	queue<uint32_t> eq;
	unordered_set<uint32_t> eus;
	eq.push(0);
	eus.insert(0);
	while (!eq.empty())
	{
		uint32_t t = eq.front();
		eq.pop();
		for (auto i : tos[t])
		{
			if (eus.count(i) == 0)
			{
				eus.insert(i);
				eq.push(i);
			}
		}
	}
	
	vector<pair<uint64_t, uint64_t>> lines;
	vector<uint32_t> deg(n + 1, 0);
	vector<uint32_t> xorid(n + 1, 0);
	uint64_t costsum = 0;
	
	for (uint32_t i = 0; i <= n; i++)
	{
		if (eus.count(i) == 0 || sus.count(i) == 0) continue;
		for (auto j : toe[i])
		{
			if (eus.count(j) == 0 || sus.count(j) == 0) continue;
			assert(cost.count(se(i, j)) != 0);
			lines.push_back({cost[se(i, j)], se(i, j)});
			costsum += cost[se(i, j)];
		}
	}
	sort(lines.begin(), lines.end(), std::greater());
	
	uint64_t ans = 0;
	
	unordered_set<uint32_t> used;
	dsu d(n + 1);
	
	for (uint32_t i = 0; i < lines.size(); i++)
	{
		uint32_t x, y, c;
		x = ses(lines[i].second);
		y = see(lines[i].second);
		c = lines[i].first;
		if (d.same(x, y)) continue;
		ans += c;
		d.merge(x, y);
	}
	
	cout << costsum - ans;
	return 0;
}