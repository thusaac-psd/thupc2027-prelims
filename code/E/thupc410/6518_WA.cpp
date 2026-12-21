#include <iostream>
#include <vector>
#include <array>
using namespace std;
typedef long long ll;
int n, ans;
string t;
vector <pair<int, int>> a, s;
void add(int l, int r)
{
	a.emplace_back(l, r);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	s.push_back({1, n / 2});
	s.push_back({n / 2 + 1, n});
	add(1, n / 2);
	while (!s.empty())
	{
		if (s.back().first == s.back().second)
			s.pop_back();
		else if (s.size() == 1)
		{
			add(s.back().first, s.back().first);
			s.pop_back();
		}
		else
		{
			auto [x1, y1] = s.back();
			s.pop_back();
			auto [x2, y2] = s.back();
			s.pop_back();
			if (x2 == y2)
			{
				s.push_back({x1, y1});
				continue;
			}
			else
			{
				int mid1 = (x1 + y1) / 2;
				int mid2 = (x2 + y2) / 2;
				add(mid1 + 1, mid2);
				s.push_back({x1, mid1});
				s.push_back({mid1 + 1, y1});
				s.push_back({x2, mid2});
				s.push_back({mid2 + 1, y2});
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