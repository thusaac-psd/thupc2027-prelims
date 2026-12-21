#include <iostream>
#include <string>

using std::cin;
using std::cout;
const int S = 30;

int cnt1[S], cnt2[S];

void solve()
{
	std::string a, b;
	cin >> a >> b;
	for (int i = 0; i < 26; ++i)
		cnt1[i] = 0, cnt2[i] = 0;
	if ((a.size() ^ b.size()) & 1)
	{
		cout << 0;
		return;
	}
	for (auto it : a)
		cnt1[it - 'a']++;
	for (auto it : b)
		cnt2[it - 'a']++;
	for (int i = 0; i < 26; ++i)
	{
		if ((cnt1[i] ^ cnt2[i]) & 1)
		{
			cout << 0;
			return;
		}
	}
	cout << 1;
}

int main()
{
	int t;
	cin >> t;
	while (t--)
		solve();
	cout << '\n';
	return 0;
}