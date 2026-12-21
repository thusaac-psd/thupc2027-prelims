#include<bits/stdc++.h>
using namespace std;
void solve()
{
	string s, t;
	cin >> s >> t;
	unsigned char d[26] = {0};
	for (auto i : s) d[i - 'a']++;
	for (auto i : t) d[i - 'a']++;
	for (auto i : d)
	{
		if (i & 1)
		{
			cout << '0';
			return;
		}
	}
	cout << '1';
}
int main()
{
	int n;
	cin >> n;
	while (n--) solve();
	return 0;
}