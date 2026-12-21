#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
int n, ans;
string s;
vector <pair<int, int>> a;
void add(int l, int r)
{
	a.emplace_back(l, r);
}
void dfs(int a, int b, int c, int d)
{
	if (a == b && c == d)
		return ;
	int mid1 = (a + b) / 2;
	int mid2 = (c + d) / 2;
	dfs(a, mid1, min(mid1 + 1, b), b);
	dfs(c, mid2, min(mid2 + 1, d), d);
	add(mid1 + 1, mid2);
}
int main()
{
	cin >> n;
	add(1, (1 + n) / 2);
	dfs(1, (1 + n) / 2, (1 + n) / 2 + 1, n);
	cout << a.size() << endl;
	for (auto [x, y] : a)
		cout << x << " " << y << endl;
	cin >> s;
	for (int i = 0; i < a.size(); i++)
		if (s[i] == '1')
			ans = max(ans, a[i].first);
	cout << (ans ? ans : n) << endl;
	return 0;
}