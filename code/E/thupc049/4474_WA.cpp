#include <bits/stdc++.h>
#define int long long
using namespace std;

inline int read()
{
	register int x = 0, f = 1;
	register char c = getchar();
	while(c < '0' || c > '9'){if(c == '-')f = -1;c = getchar();}
	while(c <= '9' && c >= '0'){x = x * 10 + c - '0';c = getchar();}
	return x * f;
}

inline void _write(int x){if(x)_write(x / 10), putchar(x % 10 + '0');return;}

inline void write(int x){if(!x)putchar('0');if(x < 0)putchar('-');_write(x > 0 ? x : -x);return;}



signed main()
{
	int n;
	cin >> n;
	if(n % 2)
	{
		int m = (n + 1) / 2;
		cout << m << endl;
		cout.flush();
		for(int i = 1;i <= (n + 1) / 2;i++)cout << i << ' ' << i + n / 2 << endl, cout.flush();
		cout.flush();
		string s;
		cin >> s;
		s = " " + s;
		for(int i = 2;i <= m;i++)
		{
			if(s[i] == '0' && s[i - 1] == '1')
			{
				cout << i - 1 << endl;
				cout.flush();
				return 0;
			}
			if(s[i] == '1' && s[i - 1] == '0')
			{
				cout << i + n / 2 << endl;
				cout.flush();
				return 0;
			}
		}
		cout << (n + 1) / 2 << endl;
		cout.flush();
	}
	else
	{
		int m = n / 2 + 1;
		cout << m << endl;
		cout.flush();
		for(int i = 1;i <= n / 2;i++)cout << i << ' ' << i + n / 2 << endl, cout.flush();
		cout << n / 2 << ' ' << n / 2 << endl, cout.flush();
		cout.flush();
		string s;
		cin >> s;
		s = "$" + s;
		for(int i = 2;i <= n / 2;i++)
		{
			if(s[i] == '0' && s[i - 1] == '1')
			{
				cout << i - 1 << endl, cout.flush();
				return 0;
			}
			if(s[i] == '1' && s[i - 1] == '0')
			{
				cout << i + n / 2 << endl, cout.flush();
				return 0;
			}
		}
		if(s[m] == '1')cout << n / 2 << endl, cout.flush();
		else cout << n / 2 + 1 << endl, cout.flush();
	}
	return 0;
}
