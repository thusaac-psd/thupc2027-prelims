#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5e5 + 10;
int n, l[N], r[N];
string s;
signed main()
{
	cin >> n;
	cout << (n + 1) / 2 << "\n";
	fflush(stdout);
	for (register int i = 1;i <= (n + 1) / 2; ++ i)
	{
		l[i] = i, r[i] = i + ((n + 1) / 2) - 1;
		cout << l[i] << " " << r[i] << endl;
		fflush(stdout);
	}
	cin >> s;
	int x = 0, y = 0;
	bool f = 0;
	for (register int i = 0;i < (n + 1) / 2; ++ i)
	{
		if (s[i] == '1' && !f)
		{
			x = i + 1, y = i + 1;
			f = 1;
		}
		else if (s[i] == '1')
		{
			y = i + 1;
		}
	}
	//cout << x << " " << y << "\n";
	if (n % 2 == 0)
	{
		if (x == 0 && y == 0)
		{
			cout << n << endl;
			fflush(stdout);
		}
		else if (x == 1)
		{
			cout << y << endl;
			fflush(stdout);
		}
		else
		{
			cout << r[x] << endl;
			fflush(stdout);
		}
	}
	else
	{
		if (x == 1)
		{
			cout << y << endl;
			fflush(stdout);
		}
		else
		{
			cout << r[x] << endl;
			fflush(stdout);
		}
	}
	return 0;
}