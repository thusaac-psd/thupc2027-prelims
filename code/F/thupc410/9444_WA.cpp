#include <iostream>
#include <array>
#include <vector>
#include <queue>
#include <random>
#include <ctime>
using namespace std;
typedef long long ll;
int n;
vector <array<int, 4>> ans;
priority_queue <pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
mt19937 rnd(time(0));
void solve()
{
	cin >> n;
	while (!q.empty())
		q.pop();
	ans.clear();
	for (int i = 1, x; i <= n; i++)
	{
		cin >> x;
		q.push({x, i});
	}
	while (q.size() != 1)
	{
		auto [x1, id1] = q.top();
		q.pop();
		auto [x2, id2] = q.top();
		q.pop();
		if (x1 != x2)
			return cout << "No\n", void();
		if (q.empty())
		{
			ans.push_back({2, id1, id2, 0});
			q.push({2 * x1, id1});
			continue;
		}
		auto [x3, id3] = q.top();
		q.pop();
		if (q.empty())
		{
			if (x1 == x2 && x1 == x3)
			{
				ans.push_back({3, id1, id2, id3});
				q.push({3 * x1, id1});
			}
			else if (x1 == x2)
			{
				ans.push_back({2, id1, id2, 0});
				q.push({2 * x1, id1});
				q.push({x3, id3});
			}
			continue;
		}
		auto [x4, id4] = q.top();
		q.pop();
		if (q.empty())
		{
			if (x1 == x2 && x1 == x3 && x1 == x4)
			{
				ans.push_back({2, id1, id2, 0});
				ans.push_back({2, id3, id4, 0});
				q.push({2 * x1, id1});
				q.push({2 * x1, id3});
			}
			else if (x1 == x2 && x1 == x3)
			{
				ans.push_back({3, id1, id2, id3});
				q.push({3 * x1, id1});
				q.push({x4, id4});
			}
			else if (x1 == x2)
			{
				ans.push_back({2, id1, id2});
				q.push({2 * x1, id1});
				q.push({x3, id3});
				q.push({x4, id4});
			}
			continue;
		}
		auto [x5, id5] = q.top();
		q.pop();
		if (q.empty())
		{
			if (x1 == x2 && x1 == x3 && x1 == x4)
			{
				ans.push_back({2, id1, id2, 0});
				ans.push_back({2, id3, id4, 0});
				q.push({2 * x1, id1});
				q.push({2 * x1, id3});
				q.push({x5, id5});
			}
			if (x1 == x2 && x1 == x3)
			{
				ans.push_back({3, id1, id2, id3});
				q.push({3 * x1, id1});
				q.push({x4, id4});
				q.push({x5, id5});
			}
			else if (x1 == x2)
			{
				ans.push_back({2, id1, id2});
				q.push({2 * x1, id1});
				q.push({x3, id3});
				q.push({x4, id4});
				q.push({x5, id5});
			}
			continue;
		}
		auto [x6, id6] = q.top();
		q.pop();
		if (x1 == x2 && x1 == x3 && x1 == x4 && x1 == x5 && x1 == x6)
		{
			if (rnd() & 1)
			{
				ans.push_back({3, id1, id2, id3});
				ans.push_back({3, id4, id5, id6});
				q.push({3 * x1, id1});
				q.push({3 * x1, id4});
			}
			else
			{
				ans.push_back({2, id1, id2, 0});
				ans.push_back({2, id3, id4, 0});
				ans.push_back({2, id5, id6, 0});
				q.push({2 * x1, id1});
				q.push({2 * x1, id3});
				q.push({2 * x1, id5});
			}
		}
		else if (x1 == x2 && x1 == x3 && x1 == x4 && x1 == x5)
			return cout << "No\n", void();
		else if (x1 == x2 && x1 == x3 && x1 == x4)
		{
			ans.push_back({2, id1, id2, 0});
			ans.push_back({2, id3, id4, 0});
			q.push({2 * x1, id1});
			q.push({2 * x1, id3});
			q.push({x5, id5});
			q.push({x6, id6});
		}
		else if (x1 == x2 && x1 == x3)
		{
			ans.push_back({3, id1, id2, id3});
			q.push({3 * x1, id1});
			q.push({x4, id4});
			q.push({x5, id5});
			q.push({x6, id6});
		}
		else if (x1 == x2)
		{
			ans.push_back({2, id1, id2});
			q.push({2 * x1, id1});
			q.push({x3, id3});
			q.push({x4, id4});
			q.push({x5, id5});
			q.push({x6, id6});
		}
		else
			return cout << "No\n", void();
	}
	cout << "Yes\n";
	cout << ans.size() << "\n";
	for (auto [op, x, y, z] : ans)
	{
		if (op == 2)
			cout << op << " " << x << " " << y << "\n";
		if (op == 3)
			cout << op << " " << x << " " << y << " " << z << "\n";
	}
}
int main()
{
	int t;
	cin >> t;
	while (t--)
		solve();
	return 0;
}