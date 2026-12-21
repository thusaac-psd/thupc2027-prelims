#include<bits/stdc++.h>
using namespace std;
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
	uint32_t n, m;
	cin >> n >> m;
	unordered_map<uint64_t, uint64_t> cost;
	vector<vector<uint32_t>> toe(n + 1), tos(n + 1);
	
	uint32_t x, y;
	uint64_t w;
	for (uint32_t i = 0; i < m; i++)
	{
		cin >> x >> y >> w;
		cost[se(x, y)] = w;
		toe[x].push_back(y);
		tos[y].push_back(x);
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
		cost[se(q[i], 0)] = 1e9+1;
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
	
	for (uint32_t i = 0; i <= n; i++)
	{
		if (eus.count(i) == 0 || sus.count(i) == 0) continue;
		for (auto j : toe[i])
		{
			if (eus.count(j) == 0 || sus.count(j) == 0) continue;
			assert(cost.count(se(i, j)) != 0);
			lines.push_back({cost[se(i, j)], se(i, j)});
		}
	}
	sort(lines.begin(), lines.end());
	
	for (uint32_t i = 0; i < lines.size(); i++)
	{
		x = ses(lines[i].second);
		y = see(lines[i].second);
		deg[x]++;
		xorid[x] ^= i;
		deg[y]++;
		xorid[y] ^= i;
	}
	
	uint64_t ans = 0;
	
	unordered_set<uint32_t> used;
	
	for (uint32_t i = 0; i < lines.size(); i++)
	{
		queue<uint32_t> idx;
		if (used.count(i) == 1) continue;
		used.insert(i);
		assert(lines[i].first <= 1e9);
		ans += lines[i].first;
		idx.push(i);
		//cout << i << ' ' << x << ' ' << y << ' ' << lines[i].first << endl;
		while (!idx.empty())
		{
			uint32_t t = idx.front();
			idx.pop();
			x = ses(lines[t].second);
			y = see(lines[t].second);
			deg[x]--;
			xorid[x] ^= t;
			if (deg[x] == 1)
			{
				//cout << "end " << x << " kill " << sumid[x] << endl;
				idx.push(xorid[x]);
				used.insert(xorid[x]);
			}
			deg[y]--;
			xorid[y] ^= t;
			if (deg[y] == 1)
			{
				//cout << "end " << y << " kill " << sumid[y] << endl;
				idx.push(xorid[y]);
				used.insert(xorid[y]);
			}
		}
	}
	
	cout << ans;
	return 0;
}