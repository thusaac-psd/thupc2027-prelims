#include <bits/stdc++.h>
using namespace std;

#define EOL '\n'
#define int long long
#define double long double
#define sqrt sqrtl

signed main()
{
	int n;
	cin >> n;
	cout << (n + 1 >> 1) << EOL;
	if (n & 1)
	{
		for (int i = 1, j = (n + 1 >> 1); j <= n; ++i, ++j)
		{
			cout << i << " " << j << EOL;
		}
		cout.flush();
		string s;
		cin >> s;
		if (s[0] == '1')
		{
			int c = 0;
			while (c < (n >> 1) && s[c + 1] == '1')
			{
				++c;
			}
			cout << c + 1 << EOL;
		}
		else
		{
			int c = n, k = (n >> 1);
			while (k && s[k - 1] == '1')
			{
				--c;
				--k;
			}
			cout << c << EOL;
		}
		cout.flush();
	}
	else
	{
		--n;
		for (int i = 1, j = (n + 1 >> 1); j <= n; ++i, ++j)
		{
			cout << i << " " << j << EOL;
		}
		cout.flush();
		string s;
		cin >> s;
		if (s.find("1") == string::npos)
		{
			cout << n + 1 << EOL;
		}
		else if (s[0] == '1')
		{
			int c = 0;
			while (c < (n >> 1) && s[c + 1] == '1')
			{
				++c;
			}
			cout << c + 1 << EOL;
		}
		else
		{
			int c = n, k = (n >> 1);
			while (k && s[k - 1] == '1')
			{
				--c;
				--k;
			}
			cout << c << EOL;
		}
		cout.flush();
	}
	return 0;
}