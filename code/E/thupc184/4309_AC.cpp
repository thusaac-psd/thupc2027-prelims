#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m,id;
string s;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	m = (n+1)/2;
	cout << m << endl;
	for(int i = 1;i <= m;i++) cout << i << " " << m+i-1 << endl;
	cin >> s;
	bool flag = 1;
	for(int i = 0;i < m;i++) flag &= (s[i] == '0');
	if(flag) cout << 2*m << endl;
	else if(s[0] == '1')
	{
		int p = 0;
		for(int i = 0;i < m;i++) p += (s[i] == '1');
		cout << p << endl;
	}
	else
	{
		for(int i = 0;i < m;i++)
		{
			if(s[i] == '1')
			{
				cout << i+m << endl;
				break;
			}
		}
	}
	return 0;
}