#include<bits/stdc++.h>
#define int long long
using namespace std;
long long se(int s, int e)
{
	return ((long long)s) << 32ll | ((long long)e);
}
int ses(long long  sese)
{
	return (int)(sese >> 32l);
}
int see(long long  sese)
{
	return (int)(sese & (0xFFFFFFFF));
}
signed main()
{
	int n, m;
	cin >> n >> m;
	unordered_map<long long, int> cost;
	vector<vector<int>> toe(n + 1), tos(n + 1);
	
	int x, y, w;
	for (int i = 0; i < m; i++)
	{
		cin >> x >> y >> w;
		cost[se(x, y)] = w;
		toe[x].push_back(y);
		tos[y].push_back(x);
	}
	
	int s, l;
	cin >> s >> l;
	
	cost[se(0, s)] = 0;
	toe[0].push_back(s);
	tos[s].push_back(0);
	
	vector<int> q(l);
	for (int i = 0; i < l; i++)
	{
		cin >> q[i];
		cost[se(q[i], 0)] = 1e9+1;
		toe[q[i]].push_back(0);
		tos[0].push_back(q[i]);
	}
	
	queue<int> sq;
	unordered_set<int> sus;
	sq.push(0);
	sus.insert(0);
	while (!sq.empty())
	{
		int t = sq.front();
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
	
	queue<int> eq;
	unordered_set<int> eus;
	eq.push(0);
	eus.insert(0);
	while (!eq.empty())
	{
		int t = eq.front();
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
	
	vector<pair<int, long long>> lines;
	vector<int> deg(n + 1, 0);
	vector<long long> sumid(n + 1, 0);
	
	for (int i = 0; i <= n; i++)
	{
		if (eus.count(i) == 0 || sus.count(i) == 0) continue;
		for (auto j : toe[i])
		{
			if (eus.count(j) == 0 || sus.count(j) == 0) continue;
			lines.push_back({cost[se(i, j)], se(i, j)});
		}
	}
	sort(lines.begin(), lines.end());
	
	for (int i = 0; i < lines.size(); i++)
	{
		x = ses(lines[i].second);
		y = see(lines[i].second);
		deg[x]++;
		sumid[x] += i;
		deg[y]++;
		sumid[y] += i;
	}
	
	long long ans = 0;
	
	unordered_set<int> used;
	
	for (int i = 0; i < lines.size(); i++)
	{
		queue<int> idx;
		if (used.count(i) == 1) continue;
		used.insert(i);
		ans += lines[i].first;
		idx.push(i);
		//cout << i << ' ' << x << ' ' << y << ' ' << lines[i].first << endl;
		while (!idx.empty())
		{
			int t = idx.front();
			idx.pop();
			x = ses(lines[t].second);
			y = see(lines[t].second);
			deg[x]--;
			sumid[x] -= t;
			if (deg[x] == 1)
			{
				//cout << "end " << x << " kill " << sumid[x] << endl;
				idx.push(sumid[x]);
				used.insert(sumid[x]);
			}
			deg[y]--;
			sumid[y] -= t;
			if (deg[y] == 1)
			{
				//cout << "end " << y << " kill " << sumid[y] << endl;
				idx.push(sumid[y]);
				used.insert(sumid[y]);
			}
		}
	}
	
	cout << ans;
	return 0;
}