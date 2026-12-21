#include<bits/stdc++.h>
using namespace std;
int T, flag, v[35];
string a, b;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while (T--)
	{
		flag = 1;
		memset(v, 0, sizeof(v));
		cin >> a >> b;
		a = " " + a;
		b = " " + b;
		for (int i = 1; i < a.size(); i++)
		{
			v[a[i] - 'a'] ^= 1;
		}
		for (int i = 1; i < b.size(); i++)
		{
			v[b[i] - 'a'] ^= 1;
		}
		for (int i = 0; i < 26; i++)
		{
			if (v[i] != 0)
			{
				flag = 0;
				break;
			}
		}
		cout << flag;
	}
	return 0;
}
