#include <iostream>
#include <string>
using namespace std;
long long n, l, r;
string s;
int main()
{
	cin >> n;
	cout << (n + 1) / 2 << endl; 
	for (int i = 1;i <= (n + 1) / 2;++i)
	{
		cout << i << " " << i + (n - 1) / 2 << endl;
	}
	cin >> s;
	for (int i = 1;i <= (n + 1) / 2;++i)
	{
		if (s[i - 1] == '1')
		{
			if (!l)
			{
				l = i;
			}
			r = i;
		}
	}
	if (!l)
	{
		cout << n;
	}
	else if (l == 1)
	{
		cout << r;
	}
	else
	{
		cout << (n - 1) / 2 + l;
	}
	cout << endl;
	return 0;
}