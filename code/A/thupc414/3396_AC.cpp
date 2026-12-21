#include <iostream>
#include <string>
#include <map>
using namespace std;
map <char, int> mp;
long long t;
string a, b;
int main()
{
	cin >> t;
	while (t--)
	{
		cin >> a >> b;
		mp.clear();
		for (int i = 0;i < a.size();++i)
		{
			++mp[a[i]];
		}
		for (int i = 0;i < b.size();++i)
		{
			++mp[b[i]];
		}
		bool flag = 1;
		for (int i = 'a';i <= 'z';++i)
		{
			if (mp[i] % 2)
			{
				flag = 0;
				break;
			}
		}
		cout << flag;
	}
	return 0;
}