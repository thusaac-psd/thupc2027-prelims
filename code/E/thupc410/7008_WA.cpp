#include <iostream>
#include <vector>
#include <queue>
#include <array>
using namespace std;
typedef long long ll;
int n, ans;
string t;
vector <pair<int, int>> a;
priority_queue <array<int, 3>> s;
void add(int l, int r)
{
	a.emplace_back(l, r);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	s.push({n / 2 - 1, 1, n / 2});
	s.push({n - n / 2 - 1, n / 2 + 1, n});
	add(1, n / 2);
	while (!s.empty())
	{
		if (s.top()[0] == 0)
			s.pop();
		else if (s.size() == 1)
		{
			auto [d, x, y] = s.top();
			s.pop();
			int mid = (x + y) / 2;
			add(x, mid);
			s.push({mid - x, x, mid});
			s.push({y - mid - 1, mid + 1, y});
		}
		else
		{
			auto [d1, x1, y1] = s.top();
			s.pop();
			auto [d2, x2, y2] = s.top();
			s.pop();
			if (x2 == y2)
			{
				s.push({y1 - y2, x1, y1});
				continue;
			}
			else
			{
				if (x1 > x2)
					swap(x1, x2), swap(y1, y2);
				int mid1 = (x1 + y1) / 2;
				int mid2 = (x2 + y2) / 2;
				add(mid1 + 1, mid2);
				s.push({mid1 - x1, x1, mid1});
				s.push({y1 - mid1 - 1, mid1 + 1, y1});
				s.push({mid2 - x2, x2, mid2});
				s.push({y2 - mid2 - 1, mid2 + 1, y2});
			}
		}
	}
	cout << a.size() << endl;
	for (auto [x, y] : a)
		cout << x << " " << y << endl;
	cin >> t;
	for (int i = 0; i < a.size(); i++)
		if (t[i] == '1')
			ans = max(ans, a[i].first);
	cout << (ans ? ans : n) << endl;
	return 0;
}