#include <bits/stdc++.h>
using namespace std;
int n;
string s;
int main()
{
	cin >> n;
	cout << n - 1 << endl;
	for (int i = 1; i < n; i++)
	{
		cout << i << " " << i << endl;
	}
	cin >> s;
	for (int i = 1; i < n; i++)
	{
		if (s[i - 1] == '1')
		{
			cout << i << endl;
			return 0;
		}
	}
	cout << n << endl;
}