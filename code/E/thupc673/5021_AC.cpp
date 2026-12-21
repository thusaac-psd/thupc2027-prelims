#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
bool f[N];
int main()
{
	int n,n2;
	cin >> n2;
	n = n2;
	if(!(n2 & 1))
	{
		n --;
	}
	int len = (n + 1) / 2;
	cout << len << endl;
	for(int i = 1;i <= n - len + 1;i ++)
	{
		cout << i << ' ' << i + len - 1 << endl;
	}
	for(int i = 1;i <= len;i ++)
	{
		char ch;
		cin >> ch;
		f[i] = ch - '0';
	}
	if(f[1] && f[len])
	{
		cout << len << endl;
	}
	if(!f[1] && f[len])
	{
		for(int i = len;i >= 1;i --)
		{
			if(!f[i])
			{
				cout << i + len << endl;
				return 0;
			}
		}
	}
	if(f[1] && !f[len])
	{
		for(int i = 1;i <= len;i ++)
		{
			if(!f[i])
			{
				cout << i - 1 << endl;
				return 0;
			}
		}
	}
	if(!f[1] && !f[len])
	{
		cout << n2 << endl;
	}
	return 0;
}