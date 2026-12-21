#include<bits/stdc++.h>
#define int long long
using namespace std;
int n , m;
string s;
signed main()
{
	ios::sync_with_stdio(0);
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	if(n == 2)
	{
		cout << "1\n1 1" << endl;
		cin >> s;
		if(s[0] == '1')
		{
			cout << "1" << endl;
		}
		else
		{
			cout << "2" << endl;
		}
		return 0;
	}
	if(n == 3)
	{
		cout << "2\n1 1\n 2 2" << endl;
		cin >> s;
		if(s[0] == '1')
		{
			cout << "1" << endl;
		}
		else if(s[0] == '2')
		{
			cout << "2" << endl; 
		}
		else
		{
			cout << "3" << endl;
		}
		return 0;
	}
	m = (n + 1) / 2;
	cout << m << "\n1 2\n";
	for(int i = 2 ; i < m ; i++)
	{
		cout << (i - 1) * 2 << ' ' << i * 2 << '\n';
	}
	cout << (m - 1) * 2 << ' ' << (m - 1) * 2 + 1 << endl;
	cin >> s;
	s = " " + s;
	for(int i = 1 ; i <= m ; i++)
	{
		if(s[i] == '1')
		{
			if(i < m && s[i + 1] == '1')
			{
				cout << i * 2 << endl;
				return 0;
			}
			else
			{
				cout << i * 2 - 1 << endl; 
				return 0;
			}
		}
	}
	cout << n << endl;
	return 0; 
}