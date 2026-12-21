#include <bits/stdc++.h>
using namespace std;
int t, s[305];
string a, b;
bool fl;
int main()
{
	cin >> t;
	while (t--)
	{
		cin >> a >> b;
		for (auto i : a) s[i]++;
		for (auto i : b) s[i]++;
		fl = true;
		for (int i = 'a'; i <= 'z'; i++)
		{
			if (s[i] % 2 != 0)
			{
				fl = false;
			}
			s[i] = 0;
		}
		cout << fl;
	}
}